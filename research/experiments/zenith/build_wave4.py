import subprocess
from pathlib import Path

BASE_SRC = Path('research/sources/former_names/solver_summit.cpp').read_text()

def rep(s, a, b):
    assert s.count(a) == 1, f"Pattern not unique ({s.count(a)}): {a[:80]!r}"
    return s.replace(a, b)

def build_exe(name, src):
    cpp = Path(f'bin/zenith/{name}.cpp')
    exe = Path(f'bin/zenith/{name}')
    cpp.write_text(src)
    subprocess.run(['g++', '-O3', '-march=native', '-std=c++23', '-Wall', '-Wno-unused-variable', '-Wno-unused-but-set-variable', str(cpp), '-o', str(exe)], check=True)
    print(f"Built {exe}")

# 1. w4_cband: ONLY Cost-Aware Band + fresh edgePrices(cur.invQG) before Band + top-4 candidates + exactWindowDP bsearch
def make_cband(s):
    s = rep(s, 'int width=244,degree=15,span=112,cap=6;', 'int width=280,degree=18,span=116,cap=7;')
    s = rep(s, 'cash[i]=(ev-grip*(res[a]+bid[b]))/unit+mix*(netEdgeTotal?netStrength(a,b):memory0.strength(a,b));',
               'double curMix=(rng.next()&1)?mix:0.25;\n   cash[i]=(ev-grip*(res[a]+bid[b]))/unit+curMix*(netEdgeTotal?netStrength(a,b):memory0.strength(a,b));')
    s = rep(s, 'double z=delta-disp*unit*(.014*abs(pi[k]-pi[j])+.2*min(4,max({0,job[j].early-pi[k],pi[k]-job[j].late})));',
               '''double costSav=0.0;
     if(j>k){
      ll dC=(pp[j]-pp[k])*job[j].o-(po[j]-po[k])*job[j].p;
      costSav=-double(dC)*INV_B;
     }
     double z=delta+0.65*costSav-disp*unit*(.014*abs(pi[k]-pi[j])+.2*min(4,max({0,job[j].early-pi[k],pi[k]-job[j].late})));''')
    s = rep(s, 'int n=1,best=-1,ix=0;double high=1.e-12,low=-1.;int owner=0,id0=-1;',
               'int n=1,ix=0;double low=-1.;struct Cand{double sc;int k,ow,id;};Cand tops[4]={{1e-12,-1,0,-1},{1e-12,-1,0,-1},{1e-12,-1,0,-1},{1e-12,-1,0,-1}};')
    s = rep(s, '''     if(tail.a==suffix.a&&tail.b==suffix.b){
      double cost=d+value[i][k+1];
      if(cost>high)high=cost,best=k,owner=j,id0=i;
     }''', '''     if(tail.a==suffix.a&&tail.b==suffix.b){
      double cost=d+value[i][k+1];
      if(cost>tops[3].sc){
       int pos=3;
       while(pos>0&&cost>tops[pos-1].sc){tops[pos]=tops[pos-1];--pos;}
       tops[pos]={cost,k,j,i};
      }
     }''')
    s = rep(s, '''  if(best>=0){
   int ids[M];ids[best]=id0;ix=owner;for(int k=best-1;k>=0;k--){auto z=route[k][ix];ids[k]=z.job;ix=z.father;}
   auto p=s.p;
   int a=rev?r-pi[best+1]:l;
   for(int k=0;k<=best;k++){
    auto&z=job[ids[rev?best-k:k]];
    for(int j=z.at;j<z.to;j++)p[a++]=s.p[j];
   }
   if(!validOrder(p))return;
   if(fullCost(p)<=B&&scoreF(p)>s.F()+1.e-12)s.init(p),offerBest(s);
  }''', '''  for(int ci=0;ci<4;ci++){
   if(tops[ci].k<0)break;
   int best=tops[ci].k,owner=tops[ci].ow,id0=tops[ci].id;
   int ids[M];ids[best]=id0;ix=owner;for(int k=best-1;k>=0;k--){auto z=route[k][ix];ids[k]=z.job;ix=z.father;}
   auto p=s.p;
   int a=rev?r-pi[best+1]:l;
   for(int k=0;k<=best;k++){
    auto&z=job[ids[rev?best-k:k]];
    for(int j=z.at;j<z.to;j++)p[a++]=s.p[j];
   }
   if(validOrder(p)&&fullCost(p)<=B&&scoreF(p)>s.F()+1.e-12){s.init(p);offerBest(s);break;}
  }''')
    # Refresh edgePrices(cur.invQG) right before Band!
    s = rep(s, '    buildNetEdges();\n    double preBF=BEST_F;',
               '    buildNetEdges();\n    edgePrices(cur.invQG);\n    double preBF=BEST_F;')
    # Proper Lagrangian binary search in exactWindowDP
    s = rep(s, 'constexpr int HSIZE=1<<17,MAX_ST=24000;', 'constexpr int HSIZE=1<<18,MAX_ST=48000;')
    s = rep(s, 'int h=int((key*0x9e3779b97f4a7c15ULL)>>(64-17));', 'int h=int((key*0x9e3779b97f4a7c15ULL)>>(64-18));')
    s = rep(s, ''' double price=1.0;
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
 }''', ''' double price=1.0,loP=1.0,hiP=-1.0;
 for(int it=0;it<8&&elapsed()<deadline;++it){
  double slope=1.0/max(1.0,Qsum+(BEST.p.empty()?s.G:BEST.G));
  auto p=solveLinear(slope,price);
  if(p.empty())break;
  ll c=fullCost(p);
  double prevBest=BEST_F;
  considerRoute(s,p);
  if(c>B){
   loP=price;
   price=(hiP>0)?0.5*(loP+hiP):min(1e6,price*2.5+0.5);
  }else{
   if(price<=1.0+1e-9){if(it>=1&&fabs(BEST_F-prevBest)<1e-12)break;continue;}
   hiP=price;
   price=0.5*(loP+hiP);
  }
 }''')
    return s

# 2. w4_heat: ONLY soft-window frequent heatBath
def make_heat(s):
    s = rep(s, 'const int chance=8, GRate=256;', 'const int chance=8, GRate=128;')
    s = rep(s, 'lo0=max(lo0,lo[u]-i+a);hi0=min(hi0,hi[u]-i+a);',
               'lo0=max(lo0,lo[u]-i+a-(pressure>0?4:0));hi0=min(hi0,hi[u]-i+a+(pressure>0?4:0));')
    return s

# 3. w4_quench: ONLY gentle cooling + pressure floor at end of anneal
def make_quench(s):
    s = rep(s, 'control=clamp(control*exp(.10*(CH*.18-feasibleSamples/32.0)),.04,4.0);',
               'double minCtrl=frac>.78?(0.04+1.0*(frac-.78)):.04;\n      control=clamp(control*exp(.10*(CH*.18-feasibleSamples/32.0)),minCtrl,4.0);')
    s = rep(s, 'adj=clamp(adj+step,-1.8,1.0);',
               'double maxAdj=frac>.76?max(-0.5,1.0-6.5*(frac-.76)):1.0;\n    adj=clamp(adj+step,-2.2,maxAdj);')
    s = rep(s, 'invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));',
               'double qCool=frac>.85?exp(-3.5*(frac-.85)):1.0;\n   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj)*qCool);')
    return s

# 4. w4_coal30: ONLY coalition chainStep keeping nextK=30 (zero extra calls!)
def make_coal30(s):
    old = '   int k0=i>j?max(a+1,b-gap):max(0,a-gap),k1=i>j?min(b-1,a+gap):min(N,b+gap);'
    new = '''   int g0=gap,g1=gap;
   if(gap==2){
    g0=min(6,max(2,i>0?coalBwd[s.p[i-1]]:2));
    g1=min(6,max(2,j<N?coalFwd[s.p[j]]:2));
   }
   int k0=i>j?max(a+1,b-g0):max(0,a-g0),k1=i>j?min(b-1,a+g1):min(N,b+g1);'''
    return rep(s, old, new)

# 5. w4_win16: ONLY adaptive WindowPenalty displacement cap (16 early -> 8 late!)
def make_win16(s):
    s = rep(s, 'bool freeAll=false;', 'bool freeAll=false;\n int maxViol=8;')
    s = rep(s, 'if(mx>8)return false;', 'if(mx>maxViol)return false;')
    s = rep(s, 'if(max(u,v)>8)return forbidden;', 'if(max(u,v)>maxViol)return forbidden;')
    s = rep(s, 'if(u>=1.0)closeWindows();',
               'win.maxViol=frac<.45?16:(frac<.70?12:8);\n     if(u>=1.0)closeWindows();')
    return s

# 6. w4_arch2: ONLY bidirectional arch (handles BOTH pos[u]+2<pos[v] AND pos[v]+2<pos[u] inside the same arch() call!)
def make_arch2(s):
    old_arch_start = ''' int b=s.pos[u]+1,c=s.pos[v];
 if(b+2>c)return false;'''
    new_arch_start = ''' int pu=s.pos[u],pv=s.pos[v];
 if(pv+2<pu){
  // Cross-arch: pos[v] < pos[u], bring [pv..pv+q) right and [pu+1-l..pu+1) left to meet at h as M1 R L M2
  int a=pv,d=pu+1;
  int q=min(d-a-2,1+r.range(archLen)),l=min(d-a-q-1,1+r.range(archLen));
  if(r.range(2))q=min(d-a-2,coalFwd[v]);
  if(r.range(2))l=min(d-a-q-1,coalBwd[u]);
  int b=a+q,c=d-l;
  if(b+2>c)return false;
  int lo0=max({b+1,lo[u]-4-l,lo[v]-5-l}),hi0=min({c-1,hi[u]+6+q,hi[v]+5+q});
  if(hi0<lo0)return false;
  for(int k=a;k<b;k++)for(int sc:succ[s.p[k]])if(s.pos[sc]>=c&&s.pos[sc]<d)return false;
  int fSuccL=N,lPredR=-1;
  for(int k=a;k<b;k++)for(int sc:succ[s.p[k]])if(s.pos[sc]>=b&&s.pos[sc]<c)fSuccL=min(fSuccL,s.pos[sc]);
  for(int k=c;k<d;k++)for(int pr:pred[s.p[k]])if(s.pos[pr]>=b&&s.pos[pr]<c)lPredR=max(lPredR,s.pos[pr]);
  lo0=max(lo0,lPredR+1);hi0=min(hi0,fSuccL);
  if(hi0<lo0)return false;
  ll OL=s.PO[b]-s.PO[a],PL=s.PP[b]-s.PP[a],OR=s.PO[d]-s.PO[c],PR=s.PP[d]-s.PP[c];
  ll baseLR=OR*PL-PR*OL;
  int i=a?s.p[a-1]:N,j=d==N?N:s.p[d],f=s.p[b],t=s.p[c-1],lb=s.p[b-1],rc=s.p[c];
  unsigned add=junction[i][f]+junction[u][v]+junction[t][j];
  unsigned sub=junction[i][v]+junction[lb][f]+junction[t][rc]+junction[u][j];
  double temp=archHeat/invT,best=0;
  int bestH=0,bestDiff=0;Move bestM;
  int oldAll=w.total?w.prefix[d]-w.prefix[a]:0;
  for(int h=lo0;h<=hi0;h++){
   int k=s.p[h-1],z=s.p[h];
   unsigned A=add+junction[k][rc]+junction[lb][z],B0=sub+junction[k][z];
   Move m;m.a=a;m.b=b;m.j=c;m.c=d-1;
   m.dGi=int(A&524287)-int(B0&524287);m.dEi=int(A>>19)-int(B0>>19);
   ll OM1=s.PO[h]-s.PO[b],PM1=s.PP[h]-s.PP[b],OM2=s.PO[c]-s.PO[h],PM2=s.PP[c]-s.PP[h];
   m.dC=baseLR+OM1*PL-PM1*OL+OR*PM2-PR*OM2;
   if(s.cost+m.dC>B&&m.dC>0)continue;
   double credit=coins[r.next()&4095]*temp;
   double raw=m.dGi*s.invQG*.001-m.dEi*2.e-6-m.dC*price*INV_B+credit;
   if(raw+pressure*oldAll<=best)continue;
   int diff=-oldAll;
   auto no=[](int){return false;};
   if(!w.freeAll){
    if(!w.run(b,h-1,-q,diff,no)||!w.run(c,d-1,a+h-b-c,diff,no)||!w.run(a,b-1,h-b+l,diff,no)||!w.run(h,c-1,l,diff,no))continue;
   }else diff=0;
   double val=deltaF(s,m,1,price)+credit-pressure*diff;
   if(val<=best)continue;
   best=val;bestH=h;bestDiff=diff;bestM=m;
  }
  if(!bestH)return false;
  int tmp[505],pos=0;
  for(int k=b;k<bestH;k++)tmp[pos++]=s.p[k];
  for(int k=c;k<d;k++)tmp[pos++]=s.p[k];
  for(int k=a;k<b;k++)tmp[pos++]=s.p[k];
  for(int k=bestH;k<c;k++)tmp[pos++]=s.p[k];
  copy(tmp,tmp+pos,s.p.begin()+a);
  s.rebuild(a,d-1);s.cost+=bestM.dC;s.Gi+=bestM.dGi;s.Ei+=bestM.dEi;s.syncGE();
  w.update(s,bestM,bestDiff);
  if(!w.total)offerBest(s);
  return true;
 }
 int b=pu+1,c=pv;
 if(b+2>c)return false;'''
    return rep(s, old_arch_start, new_arch_start)

build_exe('w4_cband', make_cband(BASE_SRC))
build_exe('w4_heat', make_heat(BASE_SRC))
build_exe('w4_quench', make_quench(BASE_SRC))
build_exe('w4_coal30', make_coal30(BASE_SRC))
build_exe('w4_win16', make_win16(BASE_SRC))
build_exe('w4_arch2', make_arch2(BASE_SRC))
print("All 6 Wave-4 clean-ablation prototypes built!")
