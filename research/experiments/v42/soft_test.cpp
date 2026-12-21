// Independent enumeration of complete orders, using exact membership masks.
#define USE_DRIVER
#include "../v36/audit36.cpp"
static long checks,orders,charged,changes,hardCalls,pruned,costReject,logReject;
static void saveRoute42(const vector<int>&p){
 copy(p.begin(),p.end(),net.p[net.n++]);
}
static void refresh42(WindowPenalty&w,const State&s){
 w.init(s);
 for(int k=0;k<N;k++)w.prefix[k+1]=w.prefix[k]+w.D[k];
 w.total=w.prefix[N];
}
static void check42(State&s,WindowPenalty*w,int offset,double price,double pressure){
 ++checks;hardCalls+=!w;charged+=w&&w->total;
 auto base=s.p,trial=base,record=BEST.p;
 double remembered=BEST_F,slope=1./(Qsum+s.G);
 vector<bool> seen(1<<N);
 for(int t=offset;t<=net.n;t++){
  int mask=0;
  for(int i=0;i<N;i++)seen[mask|=1<<(t==net.n?base[i]:net.p[t][i])]=true;
 }
 struct Score{ll cost;int penalty;double guide,trueValue,plain;};
 auto score=[&](const vector<int>&p){
  ll cost=0,ctx=L0,g=0,e=0;
  for(int i=0;i<N;i++){
   int u=p[i];cost+=ctx*PIN[u]+O[u]*POUT[u];ctx+=O[u];
   if(i){unsigned x=SR[p[i-1]*N+u];g+=x&131071;e+=x>>17;}
  }
  int pen=w?checkPenalty(p,*w):0;
  double f=log(Qsum+.001*g)-.000002*e-double(cost)/B;
  double approx=.001*g*slope-.000002*e;
  return Score{cost,pen,approx-price*cost/B-pressure*pen,f-(price-1.)*cost/B-pressure*pen,f};
 };
 auto initial=score(base);
 double best=initial.guide;
 auto dfs=[&](auto&&self,int i,int mask)->void{
  if(i==N){
   ++orders;
   if(!precedence(trial))return;
   best=max(best,score(trial).guide);return;
  }
  for(int u=0;u<N;u++)if(!(mask>>u&1)&&seen[mask|(1<<u)]){
   if(i<lo[u]-(w?8:0)||i>hi[u]+(w?8:0)){++pruned;continue;}
   trial[i]=u;self(self,i+1,mask|(1<<u));
  }
 };
 dfs(dfs,0,0);
 proposal42.clear();
 net.solve(s,1.e6,offset,w,price,pressure);
 auto result=proposal42.empty()?base:proposal42;
 assert(int(result.size())==N);
 int mask=0;
 for(int u:result){assert(0<=u&&u<N&&!(mask>>u&1));mask|=1<<u;assert(seen[mask]);}
 auto got=score(result);
 assert(precedence(result)&&(w?got.penalty!=w->forbidden:validOrder(result)));
 assert(abs(got.guide-best)<1.e-10);
 bool offered=!proposal42.empty()&&got.cost<=B;
 bool accept=offered&&got.trueValue-initial.trueValue>1.e-12;
 costReject+=!proposal42.empty()&&!offered;logReject+=offered&&!accept;
 if(offered&&!got.penalty&&got.plain>remembered+1.e-12)record=result,remembered=got.plain;
 assert(abs(BEST_F-remembered)<1.e-10&&BEST.p==record&&validOrder(BEST.p)&&BEST.cost<=B);
 assert(s.p==(accept?result:base)&&s.cost<=B);
 changes+=accept;
 if(w)assertState(s,*w);
}
static void targeted42(){
 WindowPenalty w;fill_n(w.multiplier,505,4);
 // Two routes differ by 11 token-cost units and 50 gain. Increase the
 // price to reverse the walk while retaining the best unpriced answer.
 for(int budget:{100,46,30}){
  auto s=generateCase(3,0,false);
  L0=1;O={1,6,1};PIN={2,1,1};POUT={1,1,1};Qsum=200;U=400;
  B=budget;INV_B=1./B;
  SR.assign(9,0);SR[3]=budget==30?99000:50000;initQ(12);
  s.init({0,1,2});BEST=s;BEST_F=s.F();refresh42(w,s);
  net.n=0;saveRoute42(s.p);saveRoute42({1,0,2});
  check42(s,&w,0,1.,0.);
  assert(!proposal42.empty()&&s.p[0]==(budget==100));
  if(budget==100){
   check42(s,&w,0,3.,0.);
   assert(s.p[0]==0&&BEST.p[0]==1);
  }
 }
 // Moving 0 nine slots is more attractive than moving it eight slots.
 // Only the latter is allowed. Stronger window pressure then undoes it.
 auto s=generateCase(10,0,false);
 hi[0]=0;O.assign(10,1);PIN.assign(10,1);POUT.assign(10,1);
 SR.assign(100,0);SR[90]=100000;SR[80]=60000;initQ(12);
 s.init({0,1,2,3,4,5,6,7,8,9});BEST=s;BEST_F=s.F();refresh42(w,s);
 net.n=0;saveRoute42(s.p);saveRoute42({1,2,3,4,5,6,7,8,9,0});saveRoute42({1,2,3,4,5,6,7,8,0,9});
 check42(s,&w,0,1.,0.);assert(s.pos[0]==8&&w.total==32&&BEST.p[0]==0);
 check42(s,&w,0,2.,.1);assert(s.pos[0]==0&&!w.total);
}
int main(){
 T_START=chrono::steady_clock::now();
 targeted42();
 for(int test=0;test<480;test++){
  int n=test%12?4+randomBits.range(5):11;
  State legal=generateCase(n,test%8,test%4==1);
  auto shuffleOrder=[&](){
   auto p=legal.p;
   for(int i=0;i<6*n;i++){
    int j=randomBits.range(n-1);
    if(!isAnc(p[j+1],p[j]))swap(p[j],p[j+1]);
   }
   return p;
  };
  net.n=0;saveRoute42(legal.p);
  for(int j=0;j<(n>8?2:24);j++)saveRoute42(shuffleOrder());
  int offset=test%9?randomBits.range(net.n):net.n;
  WindowPenalty w;
  for(int u=0;u<n;u++)w.multiplier[u]=4+randomBits.range(17);
  State s=legal;
  auto p=shuffleOrder();if(checkPenalty(p,w)!=w.forbidden)s.init(p);
  B=max(s.cost,legal.cost);if(test%3)B+=ll(B*randomBits.uni());
  INV_B=1./B;BEST=legal;BEST_F=legal.F();
  refresh42(w,s);
  check42(s,&w,offset,1.+3*randomBits.uni(),.00001*randomBits.uni());
  check42(s,&w,offset,1.,.005*randomBits.uni());
  check42(s,&w,0,1.+randomBits.uni(),.0005*randomBits.uni());
  check42(legal,nullptr,offset,1.,0.);
  auto last=s;proposal42.clear();
  net.solve(last,-1.,0,&w,2.,.001);
  assert(last.p==s.p&&proposal42.empty());assertState(last,w);
 }
 assert(charged&&changes&&costReject&&logReject&&pruned);
 printf("Exact trellis checks %ld (%ld hard), complete orders %ld, charged starts %ld, moves %ld, budget rejections %ld, nonlinear rejections %ld, timeouts 480.\n",checks,hardCalls,orders,charged,changes,costReject,logReject);
}
