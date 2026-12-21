// Small exhaustive audit, independent of the gap DP, including original
// bounds before propagation. Enumerate permutations of whole pieces.
int main(){
 T_START=chrono::steady_clock::now();CPU_START=clock();
 RNG r{8246119};ll trials=0,valid=0,better=0,full=0,moved=0,reused=0;
 for(int t=0;t<8000;t++){
  N=3+r.range(8);lo.resize(N);hi.resize(N);O.resize(N);PIN.resize(N);
  succ.assign(N,{});pred.assign(N,{});SR.resize(N*N);
  Qsum=10.+r.range(100)*N;B=5000+1000*r.range(1200);INV_B=1./B;
  for(auto&v:SR)v=r.range(100001)+(r.range(1001)<<17);
  vector<int> p(N);iota(p.begin(),p.end(),0);
  for(int i=N;i>1;--i)swap(p[i-1],p[r.range(i)]);
  int deps=t%4?1+r.range(5):0;
  for(int i=0;i<N;++i){
   int u=p[i];
   lo[u]=t%3?r.range(i+1):0;hi[u]=t%3?i+r.range(N-i):N-1;
   O[u]=r.range(2400);PIN[u]=r.range(320);
   coalFwd[u]=1+r.range(4);
   res[u]=r.uni();bid[u]=r.uni();
   for(int j=0;j<i;++j)if(r.range(18)<deps){
    succ[p[j]].push_back(u);pred[u].push_back(p[j]);
   }
  }
  State s;s.init(p);
  auto&w=skylift;
  int W=1+r.range(8);
  w.arrange(s,r,W,1+r.range(4),1+r.range(4),r.range(4));
  moved+=N-w.count;
  vector<int> jobs;
  vector<Skylift::Block> pieces;
  int cnt[9]={};
  for(int i=0;i<N;i+=w.block[i].n){
   jobs.push_back(i);pieces.push_back(w.block[i]);
   if(w.block[i].ch<8&&cnt[w.block[i].ch]++)reused++;
  }
  double price=.4+2.*r.uni();
  vector<int> out(N,-1),route(N);
  double y=w.solve(s,out,1.e9,price);
  if(y<=w.bad/2||!validOrder(out))abort();
  auto val=[&](const vector<int>&u){
   ll g,e;fullGEi(u,g,e);
   return g*.001*s.invQG-e*.000002-fullCost(u)*INV_B*price;
  };
  double maxv=-1.e29;bool got=false;
  auto walk=[&](auto&&self,int used,int at,int a)->void{
   if(at==N){
    trials++;
    if(!validOrder(route))return;
    valid++;if(route==out)got=true;
    maxv=max(maxv,val(route));return;
   }
   for(int j=0;j<(int)pieces.size();j++)if(!(used>>j&1)){
    auto&v=pieces[j];
    if(v.ch==w.K?v.g!=a:(a<v.l0||a>v.h0))continue;
    copy_n(p.begin()+v.at,v.n,route.begin()+at);
    self(self,used|(1<<j),at+v.n,a+(v.ch==w.K));
   }
  };
  walk(walk,0,0,0);
  if(!got||fabs(val(out)-maxv)>1.e-7){fprintf(stderr,"FAIL %d %d %.12f %.12f\n",t,N,val(out),maxv);return 3;}
  better+=maxv>val(p)+1.e-8;full+=s.cost<=B;
 }
 printf("8000 exact comparisons %lld enumerated %lld legal %lld improved %lld pieces and agents extracted %lld reused channels %lld feasible initial\n",trials,valid,better,moved,reused,full);
}
