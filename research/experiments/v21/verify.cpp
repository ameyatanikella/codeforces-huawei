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
   for(int dir=0;dir<2;dir++){
    vector<int>x;int used=0;double oracle=a.F();
    auto go=[&](auto&&self)->void{
     if((int)x.size()==N){
      vector<int>r=x;if(dir)reverse(r.begin(),r.end());
      if(validOrder(r))oracle=max(oracle,scoreF(r));
      return;
     }
     int last=-1;
     for(auto *par:{&a,&t}){
      int k=0;
      while(used>>par->p[dir?N-1-k:k]&1)++k;
      int v=par->p[dir?N-1-k:k];
      if(v==last)continue;
      last=v;used|=1<<v;x.push_back(v);self(self);x.pop_back();used^=1<<v;
     }
    };
    go(go);
    State z=a;twin(z,t,dir,1e8,N,1);
    assert(validOrder(z.p));assert(abs(z.F()-oracle)<1e-10);++cases;
   }
   int K=1+g.range(4);vector<int>r=p;
   double val=a.F();
   auto enumerate=[&](auto&&self,int i)->void{
    if(i==N){if(validOrder(r))val=max(val,scoreF(r));return;}
    r[i]=i;self(self,i+1);
    for(int b=i+1;b<N;b++)for(int d=b+1;d<=N;d++)for(int c=b;c<d;c++){
     if(c>b&&(b-i>K||d-c>K))continue;
     int k=i;
     for(int t=c;t<d;t++)r[k++]=t;
     for(int t=b;t<c;t++)r[k++]=t;
     for(int t=i;t<b;t++)r[k++]=t;
     self(self,d);
    }
   };
   enumerate(enumerate,0);
   vector<double>e((N+1)*(N+1));
   for(int i=0;i<N;i++)for(int j=0;j<N;j++)e[i*(N+1)+j]=-.002*rv(i,j);
   State z=a;stitch(z,1e8,K,1,e);
   assert(validOrder(z.p));assert(abs(z.F()-val)<1e-10);++cases;
  }else{
   propagateWindows();edgePrices(1./U);makeCandidates();initQ(12);updateCoalitions(a,g);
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
