import subprocess
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor

base = Path('research/sources/former_names/solver_spinnaker.cpp').read_text()
ckey = '#else\nstatic double elapsed(){\n'
assert base.count(ckey) == 1
base_cpu = base.replace(ckey, ckey + ' return double(clock()-CPU_START)/CLOCKS_PER_SEC;\n', 1)

def must_rep(s, old, new, lbl=''):
    c = s.count(old)
    assert c == 1, f"{lbl}: expected 1 occurrence of {old[:70]!r}, found {c}"
    return s.replace(old, new, 1)

variants = {}

# 1. s8_fan: Port spinnaker's recent.alternative() + agreeing-path gap preservation to fan()
s = base_cpu
s = must_rep(s,
    ''' int i=s.pos[u]+1,e=tableQ[u][a>>35&31],v=e&65535;
 if(int(a>>46&7)<oldP&&recent.count>=4){
  v=recent.next[u][(a>>56)*recent.count>>8];if(v<0)return false;
  e=v;
 }''',
    ''' int id=0,i=s.pos[u]+1,e=tableQ[u][a>>35&31],v=e&65535;
 if(int(a>>46&7)<oldP&&recent.count>=4){
  id=((a>>56)*recent.count)>>8;
  v=recent.next[u][id];
  if(v<0||s.at(i)==v){
   id=recent.alternative(u,id,(a>>4)&255);v=recent.next[u][id];
   if(v<0)return false;
  }
  e=v;
 }''', 'fan_alt')
s = must_rep(s,
    ' int gap=int(a>>43&7)<coalP?(side?coalFwd[v]:coalBwd[u]):1+int(((a>>50)*nShift)>>14);',
    ''' int gap=int(a>>43&7)<coalP?(side?coalFwd[v]:coalBwd[u]):1+int(((a>>50)*nShift)>>14);
 if(!(e>>16)&&int(a>>46&7)<oldP&&recent.count>=4){
  int ref=id;gap=1;
  if(side){while(j+gap<N&&recent.next[s.p[j+gap-1]][ref]==s.p[j+gap])++gap;}
  else{while(i-1>=gap&&recent.next[s.p[i-1-gap]][ref]==s.p[i-gap])++gap;}
 }''', 'fan_gap')
variants['s8_fan'] = s

# 2. s8_topback: Fix chainStep bottom-up retried bug -> allow retries at top levels (depth >= prevDepth - 1)
s = base_cpu
s = must_rep(s,
    '''static bool retried;
static bool chainStep(State&s,WindowPenalty&w,const Move&m,double room,double price,double pressure,int depth){
 if(depth==prevDepth)retried=false;''',
    '''static int retriesLeft;
static bool chainStep(State&s,WindowPenalty&w,const Move&m,double room,double price,double pressure,int depth){
 if(depth==prevDepth)retriesLeft=2;''', 'tb_decl')
s = must_rep(s,
    '  const bool branch=depth&&!retried;',
    '  const bool branch=depth>=prevDepth-1&&depth>0&&retriesLeft>0;', 'tb_cond')
s = must_rep(s,
    '''   if(backup.b&&!retried){
    retried=true;
    if(chainStep(s,w,backup,credit,price,pressure,depth-1))return true;
   }''',
    '''   if(backup.b&&retriesLeft>0){
    --retriesLeft;
    if(chainStep(s,w,backup,credit,price,pressure,depth-1))return true;
   }''', 'tb_use')
variants['s8_topback'] = s

# 3. s8_cband: Cost-aware Band (fresh duals + costSav + width=384, cap=7, deg=18) + exactWindowDP (maxC<=26 + [loP,hiP] BS)
s = base_cpu
s = must_rep(s,
    'int width=244,degree=15,span=112,cap=6;',
    'int width=384,degree=18,span=112,cap=7;', 'cb_params')
s = must_rep(s,
    'double z=delta-disp*unit*(.014*abs(pi[k]-pi[j])+.2*min(4,max({0,job[j].early-pi[k],pi[k]-job[j].late})));',
    '''ll cInv=j>k?((pp[j]-pp[k])*job[j].o-(po[j]-po[k])*job[j].p):((po[k]-po[j+1])*job[j].p-(pp[k]-pp[j+1])*job[j].o);
     double cSav=clamp(-double(cInv)*INV_B,-0.5*unit,1.5*unit);
     double z=delta+0.85*cSav-disp*unit*(.014*abs(pi[k]-pi[j])+.2*min(4,max({0,job[j].early-pi[k],pi[k]-job[j].late})));''', 'cb_cost')
s = must_rep(s,
    '    static Band w;\n    w.apply(cur,rng,TL*.98);',
    '''    fill_n(res,N,0.0);fill_n(bid,N,0.0);edgePrices(cur.invQG);alternatives(cur);
    static Band w;
    w.apply(cur,rng,TL*.98);''', 'cb_duals')
s = must_rep(s, 'if(maxC>20)return;', 'if(maxC>26)return;', 'cb_ew1')
s = must_rep(s, 'int szK=(int)C[k].size(),nextBit[22];', 'int szK=(int)C[k].size(),nextBit[28];', 'cb_ew2')
s = must_rep(s,
    ''' double price=1.0;
 for(int it=0;it<5&&elapsed()<deadline;++it){
  double slope=1.0/max(1.0,Qsum+(BEST.p.empty()?s.G:BEST.G));
  auto p=solveLinear(slope,price);
  if(p.empty())break;
  ll c=fullCost(p);
  double prevBest=BEST_F;
  considerRoute(s,p);
  if(c>B)price=min(1e6,price*2.5+0.5);
  else if(price>1.0)price=max(1.0,0.5*(1.0+price));
  else if(it>=1&&fabs(BEST_F-prevBest)<1e-12)break;
 }''',
    ''' double loP=1.0,hiP=-1.0,price=1.0;
 for(int it=0;it<10&&elapsed()<deadline;++it){
  double slope=1.0/max(1.0,Qsum+(BEST.p.empty()?s.G:BEST.G));
  auto p=solveLinear(slope,price);
  if(p.empty())break;
  ll c=fullCost(p);
  double prevBest=BEST_F;
  considerRoute(s,p);
  if(c>B){loP=price;price=hiP<0?min(1e6,price*2.5+0.5):0.5*(loP+hiP);}
  else if(price<=1.0+1e-9){if(it>=1&&fabs(BEST_F-prevBest)<1e-12)break;}
  else{hiP=price;price=0.5*(loP+hiP);if(hiP-loP<1e-3*max(1.0,loP))break;}
 }''', 'cb_ew3')
variants['s8_cband'] = s

# 4. s8_braid: Coalition-scale braid + merit refresh at mirror + crossing arch
s = base_cpu
s = must_rep(s,
    '  uint64_t w=r.next();int i=1+int(((w>>32)*width)>>32);\n  int k=(w&15)<(unsigned)bias?i:1+int(((w>>8&65535)*width)>>16);',
    '''  uint64_t w=r.next();int i=1+int(((w>>32)*width)>>32);
  int k=(w&15)<(unsigned)bias?i:1+int(((w>>8&65535)*width)>>16);
  if((w&32)&&j==1){
   int ci=w&16?coalBwd[s.p[x-1]]:coalFwd[s.p[x]];
   int ck=w&16?coalBwd[s.p[y-1]]:coalFwd[s.p[y]];
   if(ci>1)i=min(ci,8);
   if(ck>1)k=min(ck,8);
  }''', 'br_coal')
s = must_rep(s,
    ' alternatives(s);makeCandidates();initQ(shortlist);prepareIncoming();',
    ''' double qqM=s.invQG;edgeScale=29000/(qqM*100+.002);
 for(int i=0;i<N;++i)for(int j=0;j<N;++j)merit[i][j]=int(edgeScale*(qqM*sv(i,j)-.002*rv(i,j)));
 edgeScale*=INV_B;
 alternatives(s);makeCandidates();initQ(shortlist);prepareIncoming();''', 'br_merit')
s = must_rep(s,
    ' int b=s.pos[u]+1,c=s.pos[v];\n if(b+2>c)return false;',
    ''' int pu=s.pos[u],pv=s.pos[v];
 if(pv+3<=pu){
  int l=min(pu+1,1+r.range(archLen)),q=min(N-pv,1+r.range(archLen));
  if(r.range(2))l=coalBwd[u];
  if(r.range(2))q=coalFwd[v];
  int a=pv,b=pv+q,d=pu+1,c=d-l;
  if(a<0||d>N||b+2>c)return false;
  int shV=(d-c)-(b-a);
  int lo0=max({b+1,lo[u]+1-shV-5,lo[v]-shV-5});
  int hi0=min({c-1,hi[u]+1-shV+5,hi[v]-shV+5});
  if(hi0<lo0)return false;
  ll O1=s.PO[b]-s.PO[a],P1=s.PP[b]-s.PP[a],O4=s.PO[d]-s.PO[c],P4=s.PP[d]-s.PP[c];
  int y=s.p[b-1],x=s.p[c],i=a?s.p[a-1]:N,j=d==N?N:s.p[d],f=s.p[b],t=s.p[c-1];
  unsigned add=junction[i][f]+junction[t][j]+junction[u][v];
  unsigned sub=junction[i][v]+junction[y][f]+junction[t][x]+junction[u][j];
  double temp=archHeat/invT,best=0;
  int bestH=0,bestDiff=0;Move bestM;
  for(int h=lo0;h<=hi0;h++){
   int k=s.p[h-1],z=s.p[h];
   unsigned A=add+junction[k][x]+junction[y][z],B0=sub+junction[k][z];
   Move m;m.type=0;m.a=a;m.b=b;m.j=c;m.c=d-1;
   m.dGi=int(A&524287)-int(B0&524287);m.dEi=int(A>>19)-int(B0>>19);
   ll O2=s.PO[h]-s.PO[b],P2=s.PP[h]-s.PP[b],O3=s.PO[c]-s.PO[h],P3=s.PP[c]-s.PP[h];
   m.dC=(O2+O4)*P1-(P2+P4)*O1+O4*P3-P4*O3;
   double credit=coins[r.next()&4095]*temp;
   double raw=m.dGi*s.invQG*.001-m.dEi*2.e-6-m.dC*price*INV_B+credit;
   int oldW=w.before(m);
   if(raw+pressure*oldW<=best)continue;
   int diff=0;
   if(!w.freeAll){
    auto no=[](int){return false;};
    diff=-oldW;
    if(!w.run(a,b-1,(h-b)+(d-c),diff,no)||!w.run(b,h-1,-(b-a),diff,no)||
       !w.run(h,c-1,d-c,diff,no)||!w.run(c,d-1,-(c-h)-(b-a),diff,no))continue;
   }
   double dv=deltaF(s,m,1,price)+credit-pressure*diff;
   if(dv<=best)continue;
   bool ok=true;
   for(int p_=a;p_<b&&ok;++p_)for(int nx:succ[s.p[p_]]){int q_=s.pos[nx];if(q_>=b&&q_<h){ok=false;break;}}
   for(int p_=c;p_<d&&ok;++p_)for(int pr:pred[s.p[p_]]){int q_=s.pos[pr];if((q_>=a&&q_<b)||(q_>=h&&q_<c)){ok=false;break;}}
   if(!ok)continue;
   best=dv;bestH=h;bestDiff=diff;bestM=m;
  }
  if(!bestH)return false;
  int h=bestH,tmp[505],idx=0;
  for(int p_=b;p_<h;++p_)tmp[idx++]=s.p[p_];
  for(int p_=c;p_<d;++p_)tmp[idx++]=s.p[p_];
  for(int p_=a;p_<b;++p_)tmp[idx++]=s.p[p_];
  for(int p_=h;p_<c;++p_)tmp[idx++]=s.p[p_];
  copy_n(tmp,d-a,s.p.data()+a);
  s.rebuild(a,d-1);s.cost+=bestM.dC;s.Gi+=bestM.dGi;s.Ei+=bestM.dEi;s.syncGE();
  w.update(s,bestM,bestDiff);
  if(!w.total)offerBest(s);
  return true;
 }
 int b=s.pos[u]+1,c=s.pos[v];
 if(b+2>c)return false;''', 'br_arch')
variants['s8_braid'] = s

# 5. s8_mx12: Relaxed soft-window barrier mx<=12 + GAP=8 (clean idle-Mac test on spinnaker)
s = base_cpu
s = must_rep(s, 'if(mx>8)return false;', 'if(mx>12)return false;', 'mx_1')
s = must_rep(s, 'if(max(u,v)>8)return forbidden;', 'if(max(u,v)>12)return forbidden;', 'mx_2')
s = must_rep(s, 'if(!w.freeAll&&(w.HIK[L]+D-C>8||w.LOK[C]+C-L>8))continue;',
                'if(!w.freeAll&&(w.HIK[L]+D-C>12||w.LOK[C]+C-L>12))continue;', 'mx_cs')
s = must_rep(s, 'if(side?(x+int(left)<lo[v]-8||x+int(left)>hi[v]+8):(y-int(left)<lo[u]-8||y-int(left)>hi[u]+8))return false;',
                'if(side?(x+int(left)<lo[v]-12||x+int(left)>hi[v]+12):(y-int(left)<lo[u]-12||y-int(left)>hi[u]+12))return false;', 'mx_q')
s = must_rep(s, 'if(side?WindowPenalty::distance(v,i-(i>j))>8:WindowPenalty::distance(u,j-(i<=j))>8)return false;',
                'if(side?WindowPenalty::distance(v,i-(i>j))>12:WindowPenalty::distance(u,j-(i<=j))>12)return false;', 'mx_f')
s = must_rep(s, 'rare=13;activeP=4;oldP=4;GAP=6;coalP=5;', 'rare=13;activeP=4;oldP=4;GAP=8;coalP=5;', 'mx_gap')
s = must_rep(s, 'multiK=4;nShift=GAP;', 'multiK=4;nShift=8;', 'mx_nsh')
variants['s8_mx12'] = s

outd = Path('bin/zenith/w8'); outd.mkdir(parents=True, exist_ok=True)
def build_one(kv):
    k, code = kv
    cpp = outd / f'{k}.cpp'
    exe = Path('bin/zenith') / k
    cpp.write_text(code)
    subprocess.run(['g++', '-O3', '-march=native', '-std=c++23', '-Wall', '-Wno-unused-function', '-Wno-unused-variable',
                    str(cpp), '-o', str(exe)], check=True)
    return k

with ThreadPoolExecutor(max_workers=4) as ex:
    built = list(ex.map(build_one, variants.items()))
print("Compiled:", built)

smoke = [next(Path('bin/cf_local/cases/s1217a').glob(f'{p}_s00_*.in')) for p in ['p03', 'p06', 'p07', 'p10', 'p13', 'p23']]
for k in built:
    for f in smoke:
        outp = outd / f'{k}_{f.stem}.out'
        with f.open() as inp, outp.open('w') as out:
            subprocess.run([f'bin/zenith/{k}'], stdin=inp, stdout=out,
                           env={'ROUTE_TL': '0.35', 'ROUTE_RNG': '12345'}, check=True)
        sc = subprocess.check_output(['bin/zenith/scorer', str(f), str(outp)], text=True).splitlines()
        assert sc[0] == 'valid: yes', f"SMOKE FAIL {k} on {f.name}: {sc}"
print("All 30 smoke tests PASSED (valid: yes)!")
