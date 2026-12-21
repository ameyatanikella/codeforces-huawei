#define main contest_main
#include "candidate.cpp"
#undef main
#include <cassert>
#include <random>
int main(){
 T_START=chrono::steady_clock::now();
 RNG g(22050323);
 int checks[2]={},ok[2]={},cases=0;
 for(int run=0;run<510;run++){
  N=run<400?3+g.range(7):50+g.range(451);
  B=1000000000000000LL;INV_B=1.0/B;Qsum=N*50;U=Qsum+100.*(N-1);
  L0=g.range(200000)+1;QG_EST=U;
  O.resize(N);PIN.resize(N);POUT.resize(N);lo.resize(N);hi.resize(N);
  succ.assign(N,{});pred.assign(N,{});SR.resize(N*N);
  for(int i=0;i<N;i++){
   O[i]=g.range(50001);PIN[i]=1+g.range(10000);POUT[i]=g.range(10000)+1;
   lo[i]=g.range(i+1);hi[i]=i+g.range(N-i);
   if(run%2==0)lo[i]=0,hi[i]=N-1;
   for(int j=0;j<N;j++)SR[i*N+j]=(run<400?0:g.range(100001))|(g.range(1001)<<17);
  }
  if(run%3!=0)for(int j=0;j<N;j++)for(int i=0;i<j;i++)if(g.range(N)<(run%3==1?1:5)){
   succ[i].push_back(j);pred[j].push_back(i);
  }
  vector<int>p(N);iota(p.begin(),p.end(),0);State a;a.init(p);
  BEST=a;BEST_F=a.F();
  if(run<400){
   // Constant G makes the linearized cost and risk oracle exact.
   auto q=p;for(int r=0;r<4*N;r++){int i=g.range(N),j=g.range(N); swap(q[i],q[j]);if(!validOrder(q))swap(q[i],q[j]);}State t;t.init(q);assert(validOrder(t.p));
   propagateWindows();slotPrices();
   for(int u=0;u<N;u++){
    ll mi[10],vmin=1LL<<61;
    fill_n(mi,N,vmin);
    for(int mask=0;mask<1<<N;mask++)if(!(mask>>u&1)){
     bool ok=true;ll cost=0;int slot=__builtin_popcount(mask);
     if(slot<lo[u]||slot>hi[u])continue;
     for(int v=0;v<N;v++)if(v!=u){
      if(mask>>v&1){
       if(isAnc(v,u)||lo[v]>=hi[u])ok=false;
       cost+=O[v]*PIN[u];
      }else{
       if(isAnc(u,v)||hi[v]<=lo[u])ok=false;
       cost+=O[u]*PIN[v];
      }
     }
     if(ok)mi[slot]=min(mi[slot],cost),vmin=min(cost,vmin);
    }
    for(int k=lowP[u];k<=highP[u];k++)assert(mi[k]-vmin==prof[u][k]);
    for(int v=0;v<N;v++)if(canBeAdj(u,v)){
     ll b=1LL<<61;
     for(int k=lowP[u];k<=highP[u];k++)if(k+1>=lowP[v]&&k+1<=highP[v])b=min(b,prof[u][k]+prof[v][k+1]);
     if(b<(1LL<<61))assert(fabs(b*INV_B-tax[u][v])<1e-15);
    }
   }
   for(int K:{2,2+g.range(N-1),N}){
    vector<int>r=p;double val=a.F();
    auto enumerate=[&](auto&&self,int i)->void{
     if(i>=N){if(validOrder(r))val=max(val,scoreF(r));return;}
     r[i]=i;self(self,i+1);
     for(int j=i+1;j<N&&j<i+K;j++){
      int k=i;
      for(int u:q)if(i<=u&&u<=j)r[k++]=u;
      if(k<N)r[k]=k;
      self(self,j+2);
     }
    };
    enumerate(enumerate,0);
    State z=a;splice(z,t,1e8,K,1);
    assert(validOrder(z.p));assert(abs(z.F()-val)<1e-10);++cases;
   }
  }else{
   propagateWindows();slotPrices();toll=.45;edgePrices(1./U);makeCandidates();initQ(12);updateCoalitions(a,g);
   share=1;period=4;clockR=run%4;corridor(a);damp=.32;localcost=.25;lockstep=.08;shove=.01;recoil=.03;tax2=.07;
   for(int i=0;i<N;i++){rerank(a,i);fillQ(i,12);}
   for(int it=0;it<2000;it++){
    int k=it%2;Move m;
    if(k?!four(a,g,m,4,6):!quick(a,g,m))continue;
    State z=a;applyMove(z,m);State rebuild;rebuild.init(z.p);
    assert(z.cost==rebuild.cost&&z.Gi==rebuild.Gi&&z.Ei==rebuild.Ei);
    assert(z.PO==rebuild.PO&&z.PP==rebuild.PP&&z.pos==rebuild.pos);
    assert(feasibleMove(a,m)==validOrder(z.p));
    WindowPenalty wp;fill_n(wp.multiplier,N,4);wp.init(a);
    bool prec=true;int wd=0,md=0;
    for(int i=0;i<N;i++){
     int w=wp.distance(z.p[i],i);wd+=4*w;md=max(md,w);
     for(int j:succ[i])prec&=z.pos[i]<z.pos[j];
    }
    auto reject=[](int x){return false;};int diff=wp.delta(a,m,0,reject);
    assert((md>8?wp.forbidden:wd)==diff);
    assert(prec==(k?fourPrec(a,m):precedenceBlock(a,m)));
    checks[k]++;if(validOrder(z.p)){ok[k]++;a=z;}
   }
  }
 }
 printf("%d small DP comparisons, %d quick rotations (%d feasible), %d separated exchanges (%d feasible)\n",cases,checks[0],ok[0],checks[1],ok[1]);
}
