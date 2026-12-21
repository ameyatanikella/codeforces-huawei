// Partition a contiguous run into two stable subsequences, early and late.
// Fix its first member in late. An early append passes every late member.
// Late members can only move to the right, so a single bound suffices.
struct Partition {
 using Bits=uint64_t;
 struct Row {
  Bits late;
  ll tokens,prices,bill;
  int x,y,n,cap;
  double value;
 };
 int wins=0,complex=0;
 double best=0;
 Bits split=0;
 int start=0,end=0;
 void search(const State&s,int a,int length,int width){
  auto edge=[&](int u,int v){
   uint32_t w=junction[u][v];
   return int(w&524287)*(.001*s.invQG)-int(w>>19)*.000002;
  };
  int y=s.p[a],x=a?s.p[a-1]:N;
  Row r[256],q[256];
  r[0]={1,O[y],PIN[y],0,x,y,0,hi[y]-a,-edge(x,y)};
  int h=1;
  for(int k=a+1;k<min(N,a+length);k++){
   int u=s.p[k],v=k+1<N?s.p[k+1]:N;
   double old=edge(s.p[k-1],u),exit=edge(u,v),link=edge(u,y);
   Bits requiresEarly=0;
   for(int p:pred[u])if(s.pos[p]>=a)requiresEarly|=Bits(1)<<(s.pos[p]-a);
   int m=0;
   for(int j=0;j<h;j++){
    const Row&t=r[j];
    if(t.n>=t.cap)continue;
    if(hi[u]>k)
     q[m++]={t.late|(Bits(1)<<(k-a)),t.tokens+O[u],t.prices+PIN[u],t.bill,
             t.x,u,t.n,min(t.cap,t.n+hi[u]-k),t.value+edge(t.y,u)-old};
    if(t.n+a<lo[u]||(t.late&requiresEarly))continue;
    ll delta=t.prices*O[u]-t.tokens*PIN[u];
    double f=t.value+edge(t.x,u)-old-delta*INV_B;
    double g=f+link+edge(t.y,v)-exit;
    if(g>best&&s.cost+t.bill+delta<=B)
     best=g,start=a,end=k,split=t.late;
    if(t.n+1<t.cap)q[m++]={t.late,t.tokens,t.prices,t.bill+delta,u,t.y,t.n+1,t.cap,f};
   }
   if(!m)break;
   if(m>width)nth_element(q,q+width,q+m,[](const Row&l,const Row&r){return l.value>r.value;});
   h=min(width,m);copy_n(q,h,r);
  }
 }
 bool apply(State&s){
  if(!split)return false;
  vector<int> p=s.p;int i=start,turns=0;
  for(int part=0;part<=1;part++)for(int k=start;k<=end;k++)
   if(int(split>>(k-start)&1)==part){
    p[i++]=s.p[k];
    if(!part&&(split>>(k-start-1)&1))++turns;
   }
  if(validOrder(p)&&fullCost(p)<=B&&scoreF(p)>s.F()+1e-12){
   s.init(p);offerBest(s);++wins;complex+=turns>1;return true;
  }
  return false;
 }
 bool pass(State&s,int length,int width,double stop){
  best=1e-11;split=0;
  for(int a=0;a<N-1;a++){
   if(!(a&7)&&elapsed()>stop)break;
   search(s,a,length,width);
  }
  return apply(s);
 }
};
