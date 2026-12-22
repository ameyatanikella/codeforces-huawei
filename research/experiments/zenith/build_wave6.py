import subprocess
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor

base = Path('research/sources/former_names/solver_summit.cpp').read_text()

# Inject pure CPU-clock timing for contention-free development benchmarking
ckey = '#else\nstatic double elapsed(){\n'
assert base.count(ckey) == 1
base_cpu = base.replace(ckey, ckey + ' return double(clock()-CPU_START)/CLOCKS_PER_SEC;\n', 1)

def must_replace(s, old, new, label=''):
    c = s.count(old)
    assert c == 1, f"{label}: expected 1 occurrence of {old[:70]!r}, found {c}"
    return s.replace(old, new, 1)

variants = {}

# 1. w6_cband: Cost-Wide Band + Fresh Duals
s = base_cpu
s = must_replace(s,
    'int width=244,degree=15,span=112,cap=6;',
    'int width=480,degree=18,span=112,cap=8;', 'cband_params')
s = must_replace(s,
    'double z=delta-disp*unit*(.014*abs(pi[k]-pi[j])+.2*min(4,max({0,job[j].early-pi[k],pi[k]-job[j].late})));',
    '''ll cInv=j>k?((pp[j]-pp[k])*job[j].o-(po[j]-po[k])*job[j].p):((po[k]-po[j+1])*job[j].p-(pp[k]-pp[j+1])*job[j].o);
     double cSav=clamp(-double(cInv)*INV_B,-0.5*unit,1.5*unit);
     double z=delta+0.85*cSav-disp*unit*(.014*abs(pi[k]-pi[j])+.2*min(4,max({0,job[j].early-pi[k],pi[k]-job[j].late})));''',
    'cband_costs')
s = must_replace(s,
    'static Band w;\n    w.apply(cur,rng,TL*.98);',
    '''fill_n(res,N,0.0);fill_n(bid,N,0.0);edgePrices(cur.invQG);
    static Band w;
    w.apply(cur,rng,TL*.98);''', 'cband_duals')
variants['w6_cband'] = s

# 2. w6_mref: Mirror fixes (coalFwd/Bwd swap) + fresh merit & duals + earlier reflect=0.25
s = base_cpu
s = must_replace(s,
    'double reflect=.45;',
    'double reflect=.25;', 'mref_reflect')
s = must_replace(s,
    'swap(res[i],bid[i]);xc[i]=0;',
    'swap(res[i],bid[i]);swap(coalFwd[i],coalBwd[i]);xc[i]=0;', 'mref_coal')
s = must_replace(s,
    'makeCandidates();initQ(shortlist);prepareIncoming();',
    '''// Refresh merit with true s.invQG and refresh duals on updated weights
 double qqM=s.invQG;edgeScale=29000/(qqM*100+.002);
 for(int i=0;i<N;++i)for(int j=0;j<N;++j)merit[i][j]=int(edgeScale*(qqM*sv(i,j)-.002*rv(i,j)));
 edgeScale*=INV_B;
 for(int pass=0;pass<4;++pass){
  for(int i=0;i<N;++i){
   double best=-1e6,second=best;
   for(int j=0;j<N;++j){
    double q=pass%2?weight[j][i]-res[j]:weight[i][j]-bid[j];
    if(q>best)second=best,best=q;
    else if(q>second)second=q;
   }
   if(second<-10)second=best<-10?0:best;
   double &x=pass%2?bid[i]:res[i];
   x=.55*x+.45*(bPrice*second+(1-bPrice)*best);
  }
 }
 makeCandidates();initQ(shortlist);prepareIncoming();''', 'mref_refresh')
variants['w6_mref'] = s

# 3. w6_arch2: Bidirectional forward + crossing arch() + earlier archStart=0.16, archEvery=24
s = base_cpu
s = must_replace(s,
    'static constexpr int archEvery=32,archLen=5;\nstatic constexpr double archStart=.29,archHeat=1.3;',
    'static constexpr int archEvery=24,archLen=5;\nstatic constexpr double archStart=.16,archHeat=1.3;', 'arch2_params')
s = must_replace(s,
    'int b=s.pos[u]+1,c=s.pos[v];\n if(b+2>c)return false;',
    '''int pu=s.pos[u],pv=s.pos[v];
 if(pv+3<=pu){
  // Crossing arch: S1=[a,b) starts at v, S4=[c,d) ends at u; reorder S1 S2 S3 S4 -> S2 S4 S1 S3 uniting u->v!
  int l=min(pu+1,1+r.range(archLen)),q=min(N-pv,1+r.range(archLen));
  if(r.range(2))l=coalBwd[u];
  if(r.range(2))q=coalFwd[v];
  int a=pv,b=pv+q,d=pu+1,c=d-l;
  if(a<0||d>N||b+2>c)return false;
  int lo0=max(b+1,min(c-1,max(lo[u]+1,lo[v])-(d-c)+q-6));
  int hi0=min(c-1,max(b+1,min(hi[u]+1,hi[v])-(d-c)+q+6));
  // Actually u ends at a+(h-b)+(d-c)-1 = h + (d-c) - (b-a) - 1, v ends at h + (d-c) - (b-a)
  int shV=(d-c)-(b-a);
  lo0=max({b+1,lo[u]+1-shV-5,lo[v]-shV-5});
  hi0=min({c-1,hi[u]+1-shV+5,hi[v]-shV+5});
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
   // Precedence: no S1->S2, no (S1 union S3)->S4
   bool ok=true;
   for(int p_=a;p_<b&&ok;++p_)for(int nx:succ[s.p[p_]]){int q_=s.pos[nx];if(q_>=b&&q_<h){ok=false;break;}}
   for(int p_=c;p_<d&&ok;++p_)for(int pr:pred[s.p[p_]]){int q_=s.pos[pr];if((q_>=a&&q_<b)||(q_>=h&&q_<c)){ok=false;break;}}
   if(!ok)continue;
   best=dv;bestH=h;bestDiff=diff;bestM=m;
  }
  if(!bestH)return false;
  int h=bestH;
  int tmp[505],idx=0;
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
 if(b+2>c)return false;''', 'arch2_cross')
variants['w6_arch2'] = s

# 4. w6_quench: Clean late-stage adj decay + cool Tend + control floor so win.total closes smoothly
s = base_cpu
s = must_replace(s,
    'adj=clamp(adj+step,-1.8,1.0);',
    'double adjHi=mainPass&&frac>0.78?1.0-2.4*(frac-0.78)/0.22:1.0;\n    adj=clamp(adj+step,-2.2,adjHi);', 'quench_adj')
s = must_replace(s,
    'control=clamp(control*exp(.10*(CH*.18-feasibleSamples/32.0)),.04,4.0);',
    'double ctrlLo=frac>0.82?0.04+1.2*(frac-0.82)/0.18:0.04;\n      control=clamp(control*exp(.10*(CH*.18-feasibleSamples/32.0)),ctrlLo,4.0);', 'quench_ctrl')
variants['w6_quench'] = s

# 5. w6_fast: M==0 fast precedence exit + exactWindowDP proper binary search + Trellis multi-price retry
s = base_cpu
s = must_replace(s,
    'static vector<vector<int>>succ,pred;',
    'static int M_EDGES=0;\nstatic vector<vector<int>>succ,pred;', 'fast_medges_decl')
s = must_replace(s,
    'int M=(int)readInt();',
    'int M=(int)readInt();M_EDGES=M;', 'fast_medges_set')
s = must_replace(s,
    'static inline bool precedenceBlock(const State&s,const Move&m){\n int a=m.a,',
    'static inline bool precedenceBlock(const State&s,const Move&m){\n if(!M_EDGES)return true;\n int a=m.a,', 'fast_pb')
s = must_replace(s,
    'static inline bool precedenceSwap(const State&s,const Move&m){\n int p1=m.a,',
    'static inline bool precedenceSwap(const State&s,const Move&m){\n if(!M_EDGES)return true;\n int p1=m.a,', 'fast_ps')
s = must_replace(s,
    'static inline bool fourPrec(const State&s,const Move&m){\n int a=m.a,',
    'static inline bool fourPrec(const State&s,const Move&m){\n if(!M_EDGES)return true;\n int a=m.a,', 'fast_fp')
s = must_replace(s,
    'constexpr int HSIZE=1<<17,MAX_ST=24000;',
    'constexpr int HSIZE=1<<18,MAX_ST=48000;', 'fast_ewdp_st')
s = must_replace(s,
    '>>(64-17));',
    '>>(64-18));', 'fast_ewdp_sh')
s = must_replace(s,
    'double price=1.0;\n for(int it=0;it<5&&elapsed()<deadline;++it){\n  double slope=1.0/max(1.0,Qsum+(BEST.p.empty()?s.G:BEST.G));\n  auto p=solveLinear(slope,price);\n  if(p.empty())break;\n  ll c=fullCost(p);\n  double prevBest=BEST_F;\n  considerRoute(s,p);\n  if(c>B)price=min(1e6,price*2.5+0.5);\n  else if(price>1.0)price=max(1.0,0.5*(1.0+price));\n  else if(it>=1&&fabs(BEST_F-prevBest)<1e-12)break;\n }',
    '''double loP=1.0,hiP=-1.0,price=1.0;
 for(int it=0;it<10&&elapsed()<deadline;++it){
  double slope=1.0/max(1.0,Qsum+(BEST.p.empty()?s.G:BEST.G));
  auto p=solveLinear(slope,price);
  if(p.empty())break;
  ll c=fullCost(p);
  double prevBest=BEST_F;
  considerRoute(s,p);
  if(c>B){
   loP=price;
   price=hiP<0?min(1e6,price*2.5+0.5):0.5*(loP+hiP);
  }else{
   if(price<=1.0+1e-9){if(it>=1&&fabs(BEST_F-prevBest)<1e-12)break;}
   else{
    hiP=price;
    price=0.5*(loP+hiP);
    if(hiP-loP<1e-3*max(1.0,loP))break;
   }
  }
 }''', 'fast_ewdp_bs')
s = must_replace(s,
    'void solve(State&s,double stop,int offset=0){',
    'void solve(State&s,double stop,int offset=0,double cPrice=1.0){', 'fast_trel_sig')
s = must_replace(s,
    'carry+=w(prior,ref)-s.PO[k]*PIN[ref]*INV_B;',
    'carry+=w(prior,ref)-cPrice*s.PO[k]*PIN[ref]*INV_B;', 'fast_trel_c1')
s = must_replace(s,
    'val-=from.tokens*PIN[z]*INV_B;',
    'val-=cPrice*from.tokens*PIN[z]*INV_B;', 'fast_trel_c2')
s = must_replace(s,
    'if(validOrder(ans)&&fullCost(ans)<=B&&scoreF(ans)>s.F()+1e-12)s.init(ans),offerBest(s);',
    '''if(validOrder(ans)){
   ll ac=fullCost(ans);
   if(ac<=B&&scoreF(ans)>s.F()+1e-12)s.init(ans),offerBest(s);
   else if(ac>B&&cPrice==1.0&&elapsed()<stop)solve(s,stop,offset,1.25);
  }''', 'fast_trel_retry')
variants['w6_fast'] = s

# 6. w6_coal: Safe coalition chainStep keeping all gap=1 and 3/5 of gap=2 intact!
s = base_cpu
s = must_replace(s,
    'int k0=i>j?max(a+1,b-gap):max(0,a-gap),k1=i>j?min(b-1,a+gap):min(N,b+gap);',
    '''int g0=gap,g1=gap;
    if(gap==2&&t>=trials-4){
     int c0=i>j?coalBwd[s.p[b-1]]:coalBwd[s.p[a]];
     int c1=i>j?coalFwd[s.p[a]]:coalFwd[s.p[b]];
     if(c0>2)g0=min(c0,8);
     if(c1>2)g1=min(c1,8);
    }
    int k0=i>j?max(a+1,b-g0):max(0,a-g0),k1=i>j?min(b-1,a+g1):min(N,b+g1);''', 'coal_gap')
variants['w6_coal'] = s

outd = Path('bin/zenith/w6')
outd.mkdir(parents=True, exist_ok=True)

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

# Smoke test all 6 on 5 diverse cases (p03 M=0, p06 sym, p10 tight, p13 narrow, p23 wide+M)
smoke_cases = [next(Path('bin/cf_local/cases/s1217a').glob(f'{p}_s00_*.in')) for p in ['p03', 'p06', 'p10', 'p13', 'p23']]
for k in built:
    for f in smoke_cases:
        outp = outd / f'{k}_{f.stem}.out'
        with f.open() as inp, outp.open('w') as out:
            subprocess.run([f'bin/zenith/{k}'], stdin=inp, stdout=out,
                           env={'ROUTE_TL': '0.3', 'ROUTE_RNG': '12345'}, check=True)
        sc = subprocess.check_output(['bin/zenith/scorer', str(f), str(outp)], text=True).splitlines()
        assert sc[0] == 'valid: yes', f"SMOKE FAIL {k} on {f.name}: {sc}"
print("All 30 smoke tests PASSED (valid: yes)!")
