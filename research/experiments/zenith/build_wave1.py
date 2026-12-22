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

# ============================================================
# Prototype 1: z_band (Cost-Aware Wide Band + 2-Stage Anneal <-> Band Co-Evolution)
# ============================================================
def make_z_band():
    s = BASE_SRC
    # 1. Cost-aware Band::prepare + wider beam + diversify mix + top-4 feasible candidates
    s = rep(s, 'int width=244,degree=15,span=112,cap=6;',
               'int width=480,degree=20,span=124,cap=9;')
    s = rep(s, 'cash[i]=(ev-grip*(res[a]+bid[b]))/unit+mix*(netEdgeTotal?netStrength(a,b):memory0.strength(a,b));',
               'double curMix=(rng.next()&1)?mix:0.25;\n   cash[i]=(ev-grip*(res[a]+bid[b]))/unit+curMix*(netEdgeTotal?netStrength(a,b):memory0.strength(a,b));')
    s = rep(s, 'double z=delta-disp*unit*(.014*abs(pi[k]-pi[j])+.2*min(4,max({0,job[j].early-pi[k],pi[k]-job[j].late})));',
               '''double costSav=0.0;
     if(j>k){
      ll dC=(pp[j]-pp[k])*job[j].o-(po[j]-po[k])*job[j].p;
      costSav=-double(dC)*INV_B;
     }
     double z=delta+0.65*costSav-disp*unit*(.014*abs(pi[k]-pi[j])+.2*min(4,max({0,job[j].early-pi[k],pi[k]-job[j].late})));''')

    # Keep top-4 completed candidates in Band::scan so budget overshoot on #1 doesn't discard #2..#4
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

    # 2. Allow a warm-reheat soft anneal pass (Stage 3) after mid-run Band!
    s = rep(s, 'static void anneal(State&s,RNG&rng,double deadline,double heat=1.0,double mu0=0.0){',
               'static void anneal(State&s,RNG&rng,double deadline,double heat=1.0,double mu0=0.0,bool warmStage=false){')
    s = rep(s, 'if(heat>.5&&N>=50)edgePrices(1.0/max(1.0,Qsum+s.G));',
               'if((heat>.5||warmStage)&&N>=50){edgePrices(1.0/max(1.0,Qsum+s.G));if(warmStage){makeCandidates();initQ(N<50?0u:13u);prepareIncoming();}}')
    s = rep(s, 'const bool adapt=N>=20,mainPass=heat>0.5;',
               'const bool adapt=N>=20,mainPass=heat>0.5||warmStage;')
    s = rep(s, 'double T0=adapt?scale*(mainPass?0.38:0.135):heat*estimateT0(s,rng,1);',
               'double T0=adapt?scale*(warmStage?0.16:(mainPass?0.38:0.135)):heat*estimateT0(s,rng,1);')
    s = rep(s, 'double reflect=.45;',
               'double reflect=warmStage?.50:.45;\n if(warmStage){origin=0.0;if(net.n>2400)net.n=2400;net.next=0.05;}')

    # 3. Replace main() post-seed schedule with 2-Stage Anneal <-> Band Co-Evolution!
    old_main = '''  {
   int mobility=0;
   for(int i=0;i<N;++i)mobility+=hi[i]-lo[i];
   double cutoff=N>=150&&mobility>.22*N*N&&M<3*N?.91:.82;

   anneal(cur,rng,TL*(N<50?.962:cutoff),.7);
   cur=BEST.p.empty()?cur:BEST;

   if(N>=50&&!BEST.p.empty()){
    double tm=elapsed();
    if(net.n)net.solve(cur,min(TL*.945,tm+TL*0.05));
    buildNetEdges();
    double preBF=BEST_F;
    static Band w;
    w.apply(cur,rng,TL*.98);
    if(net.n&&BEST_F>preBF+1e-12&&elapsed()<TL*.990){
     cur=BEST;
     net.solve(cur,min(TL*.992,elapsed()+TL*0.015),max(0,net.n-960));
    }
   }
  }'''
    new_main = '''  {
   if(N<50){
    anneal(cur,rng,TL*.962,.7);
    cur=BEST.p.empty()?cur:BEST;
   }else{
    int mobility=0;
    for(int i=0;i<N;++i)mobility+=hi[i]-lo[i];
    bool wide=N>=150&&mobility>.22*N*N&&M<3*N;
    double c1=wide?.70:.64;
    anneal(cur,rng,TL*c1,.7);
    cur=BEST.p.empty()?cur:BEST;
    static Band w;
    if(!BEST.p.empty()){
     if(net.n)net.solve(cur,min(TL*(c1+.03),elapsed()+TL*0.025));
     buildNetEdges();
     w.apply(cur,rng,TL*(c1+.09));
     cur=BEST;
    }
    // Stage 3: Warm soft anneal to dissolve block boundaries in the new Band basin!
    double c2=wide?.91:.87;
    if(elapsed()<TL*(c2-.02)){
     anneal(cur,rng,TL*c2,.35,0.0,true);
     cur=BEST.p.empty()?cur:BEST;
    }
    if(!BEST.p.empty()){
     double tm=elapsed();
     if(net.n)net.solve(cur,min(TL*.93,tm+TL*0.03));
     buildNetEdges();
     double preBF=BEST_F;
     w.apply(cur,rng,TL*.985);
     if(net.n&&BEST_F>preBF+1e-12&&elapsed()<TL*.991){
      cur=BEST;
      net.solve(cur,min(TL*.993,elapsed()+TL*0.012),max(0,net.n-960));
     }
    }
   }
  }'''
    s = rep(s, old_main, new_main)
    return s

# ============================================================
# Prototype 2: z_swap (swapBath Equal-Length Chain Exchange + crossArch + dynamic edgePrices)
# ============================================================
def make_z_swap():
    s = BASE_SRC
    # 1. Dynamic edgePrices in mirror() so res/bid match current s.G
    s = rep(s, 'makeCandidates();initQ(shortlist);prepareIncoming();',
               '''for(int pass=0;pass<2;++pass){
  for(int i=0;i<N;++i){
   double best=-1e6,second=best;
   for(int j=0;j<N;++j){
    double q=pass%2?weight[j][i]-res[j]:weight[i][j]-bid[j];
    if(q>best)second=best,best=q;
    else if(q>second)second=q;
   }
   if(second<-10)second=best<-10?0:best;
   double &x=pass%2?bid[i]:res[i];
   x=.5*x+.5*(bPrice*second+(1-bPrice)*best);
  }
 }
 makeCandidates();initQ(shortlist);prepareIncoming();''')

    # 2. Add swapBath + crossArch right after arch()
    swap_code = '''
// Full-route equal-length block exchange scan. Swapping X=[a,a+L) with Y=[c,c+L)
// shifts ALL intervening agents by ZERO slots, bypassing the window wall while
// directly optimizing Smith-ratio cost and link boundaries across the entire route.
static bool swapBath(State&s,WindowPenalty&w,RNG&r,double invT,double price,double pressure){
 int a=(BADN&&r.range(3)==0)?s.pos[BADA[r.range(BADN)]]:r.range(N);
 int L=(r.range(2)==0)?min(10,coalFwd[s.p[a]]):(1+r.range(8));
 if(a+L>N||2*L>=N)return false;
 int b=a+L;
 int loX=0,hiX=N-L,fSuccX=N,lPredX=-1;
 for(int k=a;k<b;k++){
  int u=s.p[k];
  loX=max(loX,lo[u]-(k-a)-8);
  hiX=min(hiX,hi[u]-(k-a)+8);
  for(int v:succ[u])if(s.pos[v]>=b)fSuccX=min(fSuccX,s.pos[v]);
  for(int v:pred[u])if(s.pos[v]<a)lPredX=max(lPredX,s.pos[v]);
 }
 int cLo=max(0,max(loX,lPredX+1));
 int cHi=min(N-L,min(hiX,fSuccX-L));
 if(cLo>cHi)return false;
 int pa=a?s.p[a-1]:N,xa=s.p[a],xb=s.p[b-1],nb=b<N?s.p[b]:N;
 unsigned subX=junction[pa][xa]+junction[xb][nb];
 int oldX=0;
 if(w.total)for(int k=a;k<b;k++)oldX+=w.D[k];
 ll OX=s.PO[b]-s.PO[a],PX=s.PP[b]-s.PP[a];
 double temp=1.1/invT,best=0.0;
 Move bestM;int bestDiff=0;bool found=false;

 for(int c=cLo;c<=cHi;c++){
  if(c+L>=a&&c<=b)continue; // skip overlapping or adjacent (adjacent is a rotation)
  int d=c+L;
  int pc=c?s.p[c-1]:N,yc=s.p[c],yd=s.p[d-1],nd=d<N?s.p[d]:N;
  // Quick endpoint window screen for Y moving to a
  if(WindowPenalty::distance(yc,a)>8||WindowPenalty::distance(yd,b-1)>8)continue;
  unsigned A=junction[pa][yc]+junction[yd][nb]+junction[pc][xa]+junction[xb][nd];
  unsigned Z=subX+junction[pc][yc]+junction[yd][nd];
  int dGi=int(A&524287)-int(Z&524287);
  int dEi=int(A>>19)-int(Z>>19);
  ll dC;
  if(a<c) dC=(s.PO[d]-s.PO[b])*(s.PP[c]-s.PP[a])-(s.PP[d]-s.PP[b])*(s.PO[c]-s.PO[a]);
  else    dC=(s.PO[b]-s.PO[d])*(s.PP[a]-s.PP[c])-(s.PP[b]-s.PP[d])*(s.PO[a]-s.PO[c]);
  if(s.cost+dC>B&&dC>0)continue;
  double credit=coins[r.next()&4095]*temp;
  double raw=dGi*s.invQG*.001-dEi*2.e-6-dC*price*INV_B+credit;
  int oldY=0;
  if(w.total)for(int k=c;k<d;k++)oldY+=w.D[k];
  if(raw+pressure*(oldX+oldY)<=best)continue;
  // Exact window delta on X and Y ONLY (middle shifts by 0!)
  int nw=0;bool wok=true;
  if(!w.freeAll){
   int shX=c-a,shY=a-c;
   for(int k=a;k<b;k++){
    int dv=max(0,max(w.LOK[k]-shX,w.HIK[k]+shX));
    if(dv>8){wok=false;break;}
    nw+=dv*w.weight[k];
   }
   if(!wok)continue;
   for(int k=c;k<d;k++){
    int dv=max(0,max(w.LOK[k]-shY,w.HIK[k]+shY));
    if(dv>8){wok=false;break;}
    nw+=dv*w.weight[k];
   }
   if(!wok)continue;
  }
  int diff=nw-oldX-oldY;
  Move m;m.type=2;
  if(a<c){m.a=a;m.b=b;m.j=c;m.c=d-1;}
  else   {m.a=c;m.b=d;m.j=a;m.c=b-1;}
  m.dGi=dGi;m.dEi=dEi;m.dC=dC;
  double val=deltaF(s,m,1,price)+credit-pressure*diff;
  if(val<=best)continue;
  // Exact precedence check: Y cannot have pred in [a,c) (if a<c) or succ in (c+L-1, b) (if c<a)
  bool pok=true;
  if(a<c){
   for(int k=c;k<d&&pok;k++)for(int pr:pred[s.p[k]])if(s.pos[pr]>=a&&s.pos[pr]<c){pok=false;break;}
  }else{
   for(int k=c;k<d&&pok;k++)for(int sc:succ[s.p[k]])if(s.pos[sc]>=d&&s.pos[sc]<b){pok=false;break;}
  }
  if(!pok)continue;
  best=val;bestM=m;bestDiff=diff;found=true;
 }
 if(!found)return false;
 applyMove(s,bestM);
 w.update(s,bestM,bestDiff);
 if(!w.total)offerBest(s);
 return true;
}

// Cross-arch: handles pos[v] < pos[u] (which arch() skipped!). Brings L=[pos[v], pos[v]+q)
// right and R=[pos[u]+1-l, pos[u]+1) left to meet at h as ... M1 R L M2 ... forming u->v at h.
static bool crossArch(State&s,WindowPenalty&w,RNG&r,double invT,double price,double pressure){
 int u=r.range(N);
 if(BADN&&r.range(3)==0)u=BADA[r.range(BADN)];
 int v=tableQ[u][r.range(32)]&65535;
 if(r.range(3)==0&&nr[u]){v=u;u=invQ[v][r.range(min(nr[v],5))];}
 int a=s.pos[v],d=s.pos[u]+1;
 if(a>=d-2)return false;
 int q=min(d-a-2,1+r.range(4)),l=min(d-a-q-1,1+r.range(4));
 if(r.range(2))q=min(d-a-2,coalFwd[v]);
 if(r.range(2))l=min(d-a-q-1,coalBwd[u]);
 int b=a+q,c=d-l;
 if(b+2>c)return false;
 int lo0=max({b+1,lo[u]-8-l,lo[v]-8-l}),hi0=min({c-1,hi[u]+8+q,hi[v]+8+q});
 if(hi0<lo0)return false;
 ll OL=s.PO[b]-s.PO[a],PL=s.PP[b]-s.PP[a],OR=s.PO[d]-s.PO[c],PR=s.PP[d]-s.PP[c];
 int i=a?s.p[a-1]:N,j=d==N?N:s.p[d],f=s.p[b],t=s.p[c-1],lb=s.p[b-1],rc=s.p[c];
 unsigned add=junction[i][f]+junction[u][v]+junction[t][j];
 unsigned sub=junction[i][v]+junction[lb][f]+junction[t][rc]+junction[u][j];
 double temp=archHeat/invT,best=0;
 int bestH=0,bestDiff=0;Move bestM;
 ll baseLR=OR*PL-PR*OL;
 // Precheck no edge L -> R
 for(int k=a;k<b;k++)for(int sc:succ[s.p[k]])if(s.pos[sc]>=c&&s.pos[sc]<d)return false;
 int fSuccL=N,lPredR=-1;
 for(int k=a;k<b;k++)for(int sc:succ[s.p[k]])if(s.pos[sc]>=b&&s.pos[sc]<c)fSuccL=min(fSuccL,s.pos[sc]);
 for(int k=c;k<d;k++)for(int pr:pred[s.p[k]])if(s.pos[pr]>=b&&s.pos[pr]<c)lPredR=max(lPredR,s.pos[pr]);
 lo0=max(lo0,lPredR+1);
 hi0=min(hi0,fSuccL);
 if(hi0<lo0)return false;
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
 // Apply: [a..b) L, [b..h) M1, [h..c) M2, [c..d) R -> M1, R, L, M2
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
'''
    s = rep(s, 'static void anneal(State&s,RNG&rng,double deadline,double heat=1.0,double mu0=0.0){',
               swap_code + '\nstatic void anneal(State&s,RNG&rng,double deadline,double heat=1.0,double mu0=0.0){')
    s = rep(s, '   if(soft&&frac>=archStart&&!(iters&(archEvery-1)))\n    for(int j=0;j<max(1,256/archEvery);j++)accepted+=arch(s,win,rng,invT,price,pressure);',
               '''   if(soft&&frac>=archStart&&!(iters&(archEvery-1)))
    for(int j=0;j<max(1,256/archEvery);j++){accepted+=arch(s,win,rng,invT,price,pressure);if(j<4)accepted+=crossArch(s,win,rng,invT,price,pressure);}
   if(soft&&frac>=.15&&!(iters&511))
    for(int j=0;j<3;j++)accepted+=swapBath(s,win,rng,invT,price,pressure);''')
    return s

# ============================================================
# Prototype 3: z_sym (2-opt Reversal for low-asymmetry instances + soft-window frequent heatBath)
# ============================================================
def make_z_sym():
    s = BASE_SRC
    # Compute asymS once in main(), use 2-opt segment reversal in anneal when asymS < 0.25!
    rev_code = '''
static double instAsymS=1.0;
static bool revMove(State&s,WindowPenalty&w,RNG&r,double invT,double price,double pressure){
 int a=(BADN&&r.range(3)==0)?s.pos[BADA[r.range(BADN)]]+1:r.range(N);
 int len=2+r.range(min(22,max(1,N-1)));
 if(a+len>N)a=max(0,N-len);
 int b=a+len-1;
 if(b<=a)return false;
 // Quick precedence check: no arc inside [a..b]
 for(int k=a;k<=b;k++)for(int v:succ[s.p[k]])if(s.pos[v]<=b)return false;
 // Window check + delta
 int old=w.total?w.prefix[b+1]-w.prefix[a]:0;
 int nw=0;
 if(!w.freeAll){
  for(int k=a;k<=b;k++){
   int np=a+b-k;
   int d=WindowPenalty::distance(s.p[k],np);
   if(d>8)return false;
   nw+=d*w.multiplier[s.p[k]];
  }
 }
 int diff=nw-old;
 // Exact dC, dGi, dEi
 ll dC=0;
 for(int i=a;i<=b;i++){
  ll oi=O[s.p[i]],pi=PIN[s.p[i]];
  ll remO=s.PO[b+1]-s.PO[i+1],remP=s.PP[b+1]-s.PP[i+1];
  dC+=remO*pi-oi*remP;
 }
 if(s.cost+dC>B&&dC>0)return false;
 int pa=a?s.p[a-1]:N,nb=b+1<N?s.p[b+1]:N;
 uint32_t addJ=junction[pa][s.p[b]]+junction[s.p[a]][nb];
 uint32_t subJ=junction[pa][s.p[a]]+junction[s.p[b]][nb];
 int dGi=int(addJ&524287)-int(subJ&524287);
 int dEi=int(addJ>>19)-int(subJ>>19);
 for(int k=a;k<b;k++){
  uint32_t nj=junction[s.p[k+1]][s.p[k]],oj=junction[s.p[k]][s.p[k+1]];
  dGi+=int(nj&524287)-int(oj&524287);
  dEi+=int(nj>>19)-int(oj>>19);
 }
 Move m;m.type=0;m.a=a;m.b=a;m.c=b;m.dGi=dGi;m.dEi=dEi;m.dC=dC;
 double d=deltaF(s,m,1,price);
 double coin=coins[r.next()&4095]/invT;
 if(d+coin<=pressure*diff)return false;
 reverse(s.p.begin()+a,s.p.begin()+b+1);
 s.rebuild(a,b);s.cost+=dC;s.Gi+=dGi;s.Ei+=dEi;s.syncGE();
 w.update(s,m,diff);
 if(!w.total)offerBest(s);
 return true;
}
'''
    s = rep(s, 'static void anneal(State&s,RNG&rng,double deadline,double heat=1.0,double mu0=0.0){',
               rev_code + '\nstatic void anneal(State&s,RNG&rng,double deadline,double heat=1.0,double mu0=0.0){')
    # Compute instAsymS in main
    s = rep(s, 'double maxRowS=0;', '''{
  double num=0,den=0;
  for(int i=0;i<N;i++)for(int j=i+1;j<N;j++){double a=sv(i,j),b=sv(j,i);num+=fabs(a-b);den+=a+b;}
  instAsymS=den>1e-9?num/den:1.0;
 }
 double maxRowS=0;''')
    # Call revMove periodically on low-asymmetry instances + allow soft slack in heatBath + more frequent heatBath
    s = rep(s, 'const int chance=8, GRate=256;', 'const int chance=8, GRate=128;')
    s = rep(s, 'lo0=max(lo0,lo[u]-i+a);hi0=min(hi0,hi[u]-i+a);',
               'lo0=max(lo0,lo[u]-i+a-(pressure>0?4:0));hi0=min(hi0,hi[u]-i+a+(pressure>0?4:0));')
    s = rep(s, '   if(soft&&frac>=archStart&&!(iters&(archEvery-1)))',
               '   if(soft&&instAsymS<0.25&&!(iters&255))for(int j=0;j<(instAsymS<0.12?6:2);j++)accepted+=revMove(s,win,rng,invT,price,pressure);\n   if(soft&&frac>=archStart&&!(iters&(archEvery-1)))')
    return s

# ============================================================
# Prototype 4: z_fast (Fast Startup + Integer Early-Exit in chainStep + Beam-Window DP for maxC<=26)
# ============================================================
def make_z_fast():
    s = BASE_SRC
    # 1. Integer early-exit in chainStep while KEEPING exact vectorized WindowPenalty::run intact!
    old_ch = '''   // Concavity bounds the log gain from above. Screen before the
   // more expensive window, budget and precedence checks.
   double rem=room+h.dGi*.001*s.invQG-.000002*h.dEi-h.dC*price*INV_B;
   int d=w.before(h);
   if(rem+pressure*d<=bound)continue;
   int p=w.delta(s,h,d,no);
   if(p==w.forbidden||rem<=pressure*p+bound)continue;'''
    new_ch = '''   if(s.cost+h.dC>B&&h.dC>0)continue;
   double rem=room+h.dGi*.001*s.invQG-.000002*h.dEi-h.dC*price*INV_B;
   int d=w.before(h);
   if(rem+pressure*d<=bound)continue;
   int p;
   if(pressure>1e-12&&Qsum+s.G>=1.0&&Qsum+s.G+h.dGi*.001>=1.0){
    int limI=(int)ceil((rem-bound)/pressure);
    p=w.delta(s,h,d,[limI](int x){return x>=limI;});
   }else p=w.delta(s,h,d,no);
   if(p==w.forbidden||rem<=pressure*p+bound)continue;'''
    s = rep(s, old_ch, new_ch)

    # 2. Skip slow sidneyOrder if edf already meets budget B; skip O(N^3) cycleCoverPath for N>250
    s = rep(s, ''' if(N>1)seeds.push_back({
  "sidney",repairToward(sidneyOrder(min(TL*0.14,elapsed()+0.55)))
 }
 );''', ''' if(N>1&&fullCost(edf)>B)seeds.push_back({
  "sidney",repairToward(sidneyOrder(min(TL*0.14,elapsed()+0.55)))
 }
 );''')
    s = rep(s, 'if(N>1&&N<=600)seeds.push_back({\n  "cc",repairToward(cycleCoverPath(coverBound))\n }\n );',
               'if(N>1&&N<=250)seeds.push_back({\n  "cc",repairToward(cycleCoverPath(coverBound))\n }\n );')

    # 3. Also trim jointSeeds from 12 to 6 prices when N>250 to save startup time for anneal
    s = rep(s, 'for(double price:prices){',
               'int jcnt=0;for(double price:prices){if(N>250&&++jcnt>6)break;')
    return s

build_exe('z_band', make_z_band())
build_exe('z_swap', make_z_swap())
build_exe('z_sym', make_z_sym())
build_exe('z_fast', make_z_fast())
print("All 4 Wave-1 prototypes built cleanly!")
