// Carry a missing run at the back of a temporary array. At each step
// close at the best gap or replace a different run and carry that run.
// The working prefix always respects precedence. No intermediate
// window, link or bill estimate is used to admit a completed move.
struct Parcel{
 OPTIONS
 METRICS
 bool drive(State&s,WindowPenalty&w,RNG&r,double invT,double price,double pressure,double stop){
  VISIT
  int x=BADN&&r.range(4)?s.pos[BADA[r.range(BADN)]]+1:r.range(N+1);
  bool back=x&&(x==N||r.range(2));
  int cap=clamp(width,1,min(16,N-1));
  int len=r.range(2)?1+r.range(1+r.range(cap)):back?coalBwd[s.p[x-1]]:coalFwd[s.p[x]];
  len=clamp(len,1,min(cap,back?x:N-x));
  int source=back?x-len:x;
  State q=s,best;
  rotate(q.p.begin()+source,q.p.begin()+source+len,q.p.end());
  q.rebuild(source,N-1);
  bool used[505]={};
  double floor=-coins[r.next()&4095]/invT,shake=noise/invT;
  auto edge=[&](int u,int v){
   unsigned h=junction[u][v];
   return (h&524287)*s.invQG*.001-(h>>19)*.000002;
  };
  auto fee=[&](int u,int i){return w.multiplier[u]*w.distance(u,i);};
  int rounds=-1;
  for(int pass=0;pass<=depth&&elapsed()<stop;pass++){
   int n=N-len,head=q.p[n],tail=q.p.back();
   int low=0,high=n,left=0,right=n;
   for(int k=n;k<N;k++){
    int u=q.p[k];used[u]=true;
    low=max(low,lo[u]-(k-n)-8);high=min(high,hi[u]-(k-n)+8);
    for(int v:pred[u])if(q.pos[v]<n)low=max(low,q.pos[v]+1);
    for(int v:succ[u])if(q.pos[v]<n)high=min(high,q.pos[v]);
   }
   if(low>high)break;
   int prefix[505],suffix[505];prefix[0]=suffix[n]=0;
   for(int i=0;i<n;i++){
    int u=q.p[i];prefix[i+1]=prefix[i]+fee(u,i);
    if(w.distance(u,i)>8)right=min(right,i);
    if(w.distance(u,i+len)>8)left=max(left,i+1);
   }
   for(int i=n;i--;)suffix[i]=suffix[i+1]+fee(q.p[i],i+len);
   int gap=-1,next=-1,size=0;
   double close=-1.e40,open=-1.e40;
   ll o=q.PO[N]-q.PO[n],p=q.PP[N]-q.PP[n];
   for(int i=low;i<=high;i++){
    int a=i?q.p[i-1]:N,b=i<n?q.p[i]:N;
    int pen=prefix[i];
    for(int k=n;k<N;k++)pen+=fee(q.p[k],i+k-n);
    ll dc=o*(q.PP[n]-q.PP[i])-p*(q.PO[n]-q.PO[i]);
    double z=edge(a,head)-edge(a,b)-price*INV_B*dc-pressure*pen;
    if(i>=left&&i<=right&&(pass||i!=source)){
     double f=z+edge(tail,b)-pressure*suffix[i];
     if(f>close)close=f,gap=i;
    }
    if(pass==depth)continue;
    // For a prospective removal [i,j) use the bill and unaffected
    // window charges as if it went back immediately after the carry.
    // Approximate its two exposed links by endpoint opportunity prices.
    for(int j=i+1;j<=min(n,i+cap);j++){
     int y=q.p[j-1];if(used[y])break;
     if(equal&&j-i!=len)continue;
     int c=j==n?N:q.p[j];
     double f=z+edge(tail,c)-edge(y,c)+credit*(res[y]+bid[b])
              -pressure*suffix[j]+shake*shock[r.next()&65535];
     if(f>open)open=f,next=i,size=j-i;
    }
   }
   if(gap>=0){
    auto path=q.p;
    rotate(path.begin()+gap,path.begin()+n,path.end());
    if(path!=s.p){
     State t;t.init(path);
     if(t.cost<=B){
      int total=0;
      for(int k=0;k<N;k++)total+=fee(path[k],k);
      if(!total)offerBest(t);
      double gain=t.F()-s.F()-(price-1.)*(t.cost-s.cost)*INV_B-pressure*(total-w.total);
      if(gain>floor)floor=gain,best=std::move(t),rounds=pass;
     }
    }
   }
   if(next<0)break;
   Move m;m.a=next;m.b=next+size;m.j=n;m.c=N-1;
   fourApply(q,m);len=size;
  }
  if(rounds<0)return false;
  COUNT
  s=std::move(best);w.init(s);
  for(int k=0;k<N;k++)w.prefix[k+1]=w.prefix[k]+w.D[k];
  w.total=w.prefix[N];
  return true;
 }
};
