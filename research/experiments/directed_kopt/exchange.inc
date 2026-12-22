// Directed alternating chains. A hole in the outgoing matching is provisionally
// closed to the first head. The opposite orientation holds a hole in the incoming
// matching instead. Each extension is reversible, even for a disconnected cover.
struct Exchange{
 static constexpr int L=505;
 Cover c;Near q;
 int part[L],marks[L],ticks=0,used[L],limit,repair=2,degree=10,depth=21;
 double expected,threshold,margin=.46,fee=.18;
 vector<int> proposed;
 RNG *gen;
 int kind,order,from=0;
 struct Stats{
  long long starts=0,steps=0,closed=0,multi=0,checks=0,legal=0,patched=0,elite=0;
  int wins[4]={},longest=0;
 } stats;
 void init(const State&s,RNG&r,double cut=1.e-12){
  gen=&r;c.init(s);threshold=expected=cut;proposed.clear();kind=order=0;
 }
 int group(int x)const{
  int i=x>>6;uint64_t h=c.marks[i]&(~0ULL<<(x&63));
  if(!h){do h=c.marks[++i];while(!h);}
  return part[i*64+__builtin_ctzll(h)];
 }
 int label(){
  int k=0;
  for(int i=0;;i=c.right[i]){
   part[i]=-1;
   if(i==N)break;
  }
  for(int i=0;;i=c.right[i]){
   if(part[i]<0){
    int j=i;
    do{
     part[j]=k;j=c.next(j);
    }while(j!=i);
    ++k;
   }
   if(i==N)break;
  }
  return k;
 }
 double raw()const{
  return (c.gain*.001*c.s->invQG-c.risk*.000002)/q.unit;
 }
 void test(int type){
  ++stats.checks;
  if(c.evaluate())return;
  ++stats.legal;
  if(type>=2)++stats.patched;
  double d=c.improvement();
  if(d>expected){
   expected=d;proposed=c.path();kind=type;
   order=c.edges-(c.to[0]==0)-(c.to[N]==N);
  }
 }
 struct Pair{int i,j;double key;};
 // Join subtours with new alternating cycles. Use a cross-component pair
 // of tails. Exchanging their destinations reduces the cycle count by one.
 void patch(int count,int trials,int type){
  Pair best[10];int n=0;
  auto consider=[&](int x,int y){
   if(group(x)==group(y))return;
   int a=c.out[x],b=c.out[y],v=c.in[c.to[x]],w=c.in[c.to[y]];
   if(q.cost[a][w]>1e6||q.cost[b][v]>1e6)return;
   double u=min(4.f,q.cost[a][v])+min(4.f,q.cost[b][w])-q.cost[a][w]-q.cost[b][v];
   if(n>=trials&&u<=best[n-1].key)return;
   if(x>y)swap(x,y);
   for(int k=0;k<n;k++)if(best[k].i==x&&best[k].j==y)return;
   int k=min(n,trials-1);
   while(k&&best[k-1].key<u)best[k]=best[k-1],--k;
   best[k]={x,y,u};n=min(trials,n+1);
  };
  for(int x=0;;x=c.right[x]){
   int u=c.out[x],v=c.in[c.to[x]];
   auto&list=q.next[u];auto&back=q.prev[v];
   for(int j=0;j<min(5,list.m);j++)consider(x,c.back[c.head(list.at[j])]);
   for(int j=0;j<min(4,back.m);j++)consider(x,c.tail(back.at[j]));
   if(x)consider(x,x-1);
   if(x<N)consider(x,x+1);
   if(x==N)break;
  }
  for(int k=0;k<n;k++){
   auto a=best[k];
   c.toggle(a.i,a.j);
   if(count==2)test(type);
   else{
    int now=label();
    if(now==count-1)patch(now,now>2?1:3,type);
   }
   c.toggle(a.i,a.j);
  }
 }
 bool commit(State&s){
  if(proposed.empty())return false;
  if(!validOrder(proposed)||fullCost(proposed)>B)return false;
  double d=scoreF(proposed)-s.F();
  if(d<=threshold||abs(d-expected)>1.e-9)return false;
  ++stats.wins[kind];stats.longest=max(stats.longest,order);
  s.init(proposed);
  return true;
 }
