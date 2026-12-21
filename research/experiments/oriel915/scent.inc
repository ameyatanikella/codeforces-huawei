// Occupancy and distinct entrances supply different evidence. A link can
// be common because it reappears, or because a particular run kept it.
struct Traces{
 struct Counter{int span,visits,last;};
 Counter count[505][505];
 float bias[505][505];
 int succ[505][10],pred[505][10],ns[505],np[505],clock=0;
 int mode=0,share=4,depth=5;double span=.5,bonus=.1,share0=.28,start=.215,stop=.956,refresh=.18;
 int enabled=0;double unit=0;
 void add(const State&s){
  clock++;
  for(int i=0;i+1<N;i++){
   int u=s.p[i],v=s.p[i+1];if(mirrored)swap(u,v);
   auto &c=count[u][v];
   if(!c.last||c.last+1<clock)c.visits++;
   c.span++;c.last=clock;
  }
 }
 void rebuild(const State&s){
  unit=.001+38*min(.01,s.invQG);fill_n(ns,N,0);fill_n(np,N,0);
  for(int u=0;u<N;u++)for(int v=0;v<N;v++){
   auto &c=mirrored?count[v][u]:count[u][v];
   bias[u][v]=0;
   if(!c.span)continue;
   double weight=span*c.span+(1-span)*3*c.visits;
   double z=weight/(.025*clock+weight);
   if(mode&64)z*=1.-.8*min(1.,c.span/double(clock));
   bias[u][v]=z;
   auto insert=[&](int *q,int&n,bool back,int id){
    int k=n;
    if(k==depth&&z<=(back?bias[q[k-1]][v]:bias[u][q[k-1]]))return;
    if(n==depth)--k;else ++n;
    while(k&&z>(back?bias[q[k-1]][v]:bias[u][q[k-1]])){q[k]=q[k-1];--k;}
    q[k]=id;
   };
   insert(succ[u],ns[u],false,v);insert(pred[v],np[v],true,u);
  }
 }
 int pick(int u,int b,int key)const{
  int n=ns[u];
  if(!n)return -1;
  int t=((key&31)*n)>>5;
  int v=succ[u][t];
  if(v!=b)return v;
  return n>1?succ[u][(t+1+((key>>5)*(n-1)>>8))%n]:-1;
 }
} scent;
