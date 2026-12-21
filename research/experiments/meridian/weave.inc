// Select compatible edits from two diverging searches in one minimum cut.
// An edit on route A is chosen on the source side, one on B is chosen
// on the sink side. Opposite orientations turn exclusions into directed
// arcs. Within a route, orient dependencies toward earlier edits on A,
// and toward later edits on B. Profit always pays for choosing the edit.
 bool settle(State&s,WindowPenalty&w,double price,double pressure,double T){
  int m=2*cap,src=m,sink=m+1;
  Dinic d(m+2);
  U pred[M]{},after[M]{},conflicts[M]{};
  for(int i=0;i<m;i++){
   auto&p=steps[i];int j=i%cap,l=i-j;
   double q=p.dg*slope-.000002*p.de-p.bill*price0-p.penalty*pen0;
   if(mode&32)q+=T*.73*(shock[draw.next()&65535]-.578);
   if(l)q=-q;
   if(q>0)d.add(src,i,q);else if(q<0)d.add(i,sink,-q);
   U z=p.need,v=U(1)<<j;
   while(z){
    int k=l+63-__builtin_clzll(z);
    if(l)d.add(k,i,100.);
    else d.add(i,k,100.);
    z&=~pred[k];v|=pred[k];
   }
   pred[i]=v;
   while(v){
    int k=l+__builtin_ctzll(v);after[k]|=U(1)<<j;v&=v-1;
   }
  }
  for(int i=0;i<cap;i++){
   auto&p=steps[i];
   U conflict=0,z=p.need;
   while(z){conflict|=conflicts[__builtin_ctzll(z)];z&=z-1;}
   for(int j=0;j<cap;j++){
    if((conflict>>j)&1)continue;
    auto&q=steps[cap+j];
    if(p.a>q.b||p.b<q.a)continue;
    d.add(i,j+cap,100.);
    conflict|=after[cap+j];
   }
   conflicts[i]=conflict;
  }
  d.flow(src,sink);auto use=d.sourceSide(src);
  int link[506];copy_n(first,N+1,link);
  ll cost=root.cost,g=root.Gi,r=root.Ei;
  int n1=0,n2=0;
  for(int i=0;i<m;i++)if(bool(use[i])==(i<cap)){
   auto&p=steps[i];
   for(int k=0;k<p.n;k++)link[p.x[k]]=p.y[k];
   cost+=p.bill;g+=p.dg;r+=p.de;
   if(i<cap)++n1;else ++n2;
  }
  if(cost>B)return false;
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
  double val=logq(g*.001)-r*.000002-price*INV_B*cost-pressure*penalty;
  double now=logq(s.G)-s.E*.002-price*INV_B*s.cost-pressure*w.total;
  if(penalty&&val<now)return false;
  if(!penalty&&!validOrder(pick.p))return false;
  pick.init(pick.p);
  if(pick.cost>B)return false;
  if(!penalty)offerBest(pick);
  if(mode&128)return false;
  if(val<=now+(mode&64?1.94:0.)*T)return false;
  if(!n1&&n2==cap)return false;
  swap(s,pick);w.total=penalty;
  if(!w.freeAll){
   w.init(s);for(int j=0;j<N;j++)w.prefix[j+1]=w.prefix[j]+w.D[j];
   w.total=w.prefix[N];
  }
  tide.record(s);return true;
 }
 bool observe(State&s,WindowPenalty&w,double price,double pressure,double T,double frac){
  if(!ready||orientation!=mirrored){
   reset(s,w,price,pressure);root=s;rootWin=w;return false;
  }
  if(bill==s.cost&&gain==s.Gi&&risk==s.Ei)return false;
  capture(s,w);
  if(size<cap)return false;
  if(size==cap){
   s=root;w=rootWin;reset(s,w,price,pressure);
   size=cap;return true;
  }
  if(size<2*cap)return false;
  bool took=settle(s,w,price,pressure,T);
  ready=false;delay=mode&256?0:mode&512?8192:2048;
  return took;
 }
} collect0;
