// A time slice of route edits forms a partial order. Replaying a move
// requires its cuts to have the same endpoint jobs and the same prefix
// sets. Intervening edits strictly inside a moved block can be omitted:
// the block keeps its job set, so its interactions with other blocks
// cost exactly the same. Track the dependency of every boundary.
struct Collector{
 using U=uint64_t;
 static constexpr int M=64;
 struct Step{
  short x[506],y[506];
  int n;
  U need;
  ll bill,dg,de;
  int penalty;
 };
 Step steps[M];
 int mode=0,size=0,cap=0,stride=0;
 bool ready=false,orientation=false;
 int prev[506],loc[506],first[506],before=0;
 U dep[506],aux[506];
 ll bill=0,gain=0,risk=0;
 double price0=1.,slope=0,pen0=0,start=0;
 State pick;
 void init(int m){
  mode=m;stride=m&1?1:m&2?64:16;cap=m&4?24:64;
  start=m&8?.23:m&16?.735:.505;
 }
 void reset(const State&s,const WindowPenalty&w,double price,double pressure){
  size=0;ready=true;orientation=mirrored;
  int x=N;
  for(int i=0;i<N;i++){
   int u=s.p[i];prev[i]=u;loc[u]=i;first[x]=u;x=u;dep[i]=0;
  }
  first[x]=N;prev[N]=loc[N]=N;dep[N]=0;
  bill=s.cost;gain=s.Gi;risk=s.Ei;before=w.total;
  price0=price*INV_B;slope=s.invQG*.001;pen0=pressure;
 }
 void capture(const State&s,const WindowPenalty&w){
  int a=0,b=N;
  while(a<N&&prev[a]==s.p[a])a++;
  if(a==N)return;
  while(b>a&&prev[b-1]==s.p[b-1])b--;
  U bit=U(1)<<size;
  Step &p=steps[size++];
  p.need=0;p.n=0;
  int x=a?s.p[a-1]:N;
  for(int k=a;k<=b;k++){
   int y=k<N?s.p[k]:N;
   int old=x==N?0:loc[x]+1;
   if(prev[old]==y)aux[k]=bit|dep[old];
   else{
    p.need|=dep[old];aux[k]=bit;
    p.x[p.n]=x;p.y[p.n++]=y;
   }
   x=y;
  }
  for(int i=a;i<b;i++)prev[i]=s.p[i],loc[prev[i]]=i;
  copy(aux+a,aux+b+1,dep+a);
  p.bill=s.cost-bill;p.dg=s.Gi-gain;p.de=s.Ei-risk;p.penalty=w.total-before;
  bill=s.cost;gain=s.Gi;risk=s.Ei;before=w.total;
 }
 // Maximum weight closure of the dependency graph. Profit is linearized
 // only for choosing a subset. Check the complete reconstructed route.
 bool settle(State&s,WindowPenalty&w,double price,double pressure,double T){
  if(size<3)return false;
  int src=size,sink=src+1;
  Dinic d(sink+1);
  U ancestry[M];
  for(int i=0;i<size;i++){
   auto&p=steps[i];
   double q=p.dg*slope-.000002*p.de-p.bill*price0-p.penalty*pen0;
   if(q>0)d.add(src,i,q);else if(q<0)d.add(i,sink,-q);
   U z=p.need,v=U(1)<<i;
   while(z){
    int j=63-__builtin_clzll(z);
    d.add(i,j,100.);
    z&=~ancestry[j];v|=ancestry[j];
   }
   ancestry[i]=v;
  }
  d.flow(src,sink);auto use=d.sourceSide(src);
  int link[506];copy_n(first,N+1,link);
  ll cost=bill,g=gain,r=risk;
  int count=0;
  for(int i=0;i<size;i++){
   auto&p=steps[i];
   if(use[i]){
    for(int k=0;k<p.n;k++)link[p.x[k]]=p.y[k];
    count++;
   }else cost-=p.bill,g-=p.dg,r-=p.de;
  }
  if(count==size||!count||cost>B)return false;
  pick.p.resize(N);int u=N;
  for(int i=0;i<N;i++){
   u=link[u];if(u==N)return false;
   pick.p[i]=u;
  }
  if(link[u]!=N)return false;
  int penalty=0;
  if(!w.freeAll)for(int i=0;i<N;i++){
   int x=pick.p[i],z=w.distance(x,i);
   if(z>8)return false;
   penalty+=w.multiplier[x]*z;
  }
  // CHECK-REPLAY
  double v=logq(g*.001)-r*.000002-price*INV_B*cost-pressure*penalty;
  double improve=v-(logq(s.G)-s.E*.002-price*INV_B*s.cost-pressure*w.total);
  double exact=logq(g*.001)-r*.000002-INV_B*cost;
  bool move=improve>(mode&32?2.5:mode&64?.0:.84)*T&&!(mode&128);
  if(!move&&(penalty||exact<=BEST_F+1.e-12))return false;
  if(penalty)return false;
  if(!validOrder(pick.p)||fullCost(pick.p)>B)return false;
  pick.init(pick.p);
  offerBest(pick);
  if(!move)return false;
  swap(s,pick);w.total=0;
  if(!w.freeAll)w.init(s);
  tide.record(s);
  return true;
 }
 bool observe(State&s,WindowPenalty&w,double price,double pressure,double T,double frac){
  if(!ready||orientation!=mirrored||frac<start){
   if(frac>=start)reset(s,w,price,pressure);
   return false;
  }
  if(bill==s.cost&&gain==s.Gi&&risk==s.Ei)return false;
  capture(s,w);
  if(size<cap)return false;
  bool took=settle(s,w,price,pressure,T);
  reset(s,w,price,pressure);
  return took;
 }
} collect0;
