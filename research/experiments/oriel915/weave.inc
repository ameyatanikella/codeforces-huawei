// Search alternating cycles of changed successors in a sparse graph.
// A chosen cycle substitutes the successor of the next cut for that of
// each cut. All in- and out-degrees are preserved. Two different cycles
// can repair each other's disconnected paths.
HX
struct Weave{
 static constexpr int K=16,H=24,L=4096;
 struct Arc{int to;float rank;};
 struct Circuit{
  int n,l,r;float value,rank;
  short p[12];
 };
 struct Slack{short early,late;};
 Slack range[505][505];
 float gain[505][505];
 int x[505],y[505],count[505],order[505],tag[505],seen[505],idx[505];
 Arc moves[505][K];
 int local[505],link[505],nextCut[505];
 Circuit store[L];
 int depth=9,width=6,branch=640,room=1500,mode=1;
 double stop=0,unit=1.,slack=.18,tol=.10,hist=.26,dist=.08,jitter=.05,high=0;
 double share[505],cost[505],dual=0.;
 int nq=0,num=0,limit=0,calls=0,wins=0,baskets=0;
 long long tries=0,closed=0;
 int stack[H];
 vector<int>best;
 void check(const State&s,const int*p,int len,double delta){
  // The successor of cut j heads the original run up to the
  // next cut to its right. Follow these runs from the fixed prefix.
  ++tries;int a[H];
  for(int i=0;i<len;i++){
   int j=i,z=p[i];while(j&&a[j-1]>z)a[j]=a[j-1],--j;
   if(j&&a[j-1]==z)return;
   a[j]=z;
  }
  for(int i=1;i<len;i++)nextCut[a[i-1]]=a[i];
  nextCut[a[len-1]]=-1;
  int v=a[0],at=v;ll dc=0,o=s.PO[v];
  for(int t=1;t<len;t++){
   int l=link[v],r=nextCut[l];
   if(r<0)return;
   auto w=range[l][r];
   if(at-l<w.early||at-l>w.late)return;
   dc+=(o-s.PO[l])*(s.PP[r]-s.PP[l]);o+=s.PO[r]-s.PO[l];
   at+=r-l;v=r;
  }
  if(s.cost+dc>B||delta-dc*INV_B/unit<=high-2.e-6)return;
  ++closed;
  vector<int>p0=s.p;
  v=at=a[0];
  for(int t=1;t<len;t++){
   int l=link[v],r=nextCut[l];
   copy_n(s.p.begin()+l,r-l,p0.begin()+at);at+=r-l;v=r;
  }
  if(!validOrder(p0)||fullCost(p0)>B)return;
  double f=(scoreF(p0)-s.F())/unit;
  if(f>high+1.e-10)high=f,best=move(p0);
 }
 void pair(const State&s){
  int count=min(room,nq);
  if(nq>count)nth_element(store,store+count,store+nq,[](auto&l,auto&r){return l.rank>r.rank;});
  int p[H];++baskets;
  for(int i=0;i<count;i++){
   if((i&15)==0&&elapsed()>=stop)break;
   auto &a=store[i];int n=a.n;
   for(int h=0;h<n;h++)p[h]=a.p[h];
   for(int j=0;j<i;j++){
    auto &b=store[j];
    if(((n+b.n)&1)||a.r<=b.l||b.r<=a.l||a.value+b.value<high-slack)continue;
    for(int h=0;h<n;h++)link[p[h]]=p[h+1==n?0:h+1];
    for(int h=0;h<b.n;h++)link[p[n+h]=b.p[h]]=b.p[h+1==b.n?0:h+1];
    check(s,p,n+b.n,a.value+b.value);
   }
  }
 }
 void visit(const State&s,int h,int n,double d){
  if(num>=branch)return;
  num++;
  if(n>=2){
   double v=d+gain[h][stack[0]];
   if(v>high-slack){
    link[h]=stack[0];
    if(n>=3&&(n&1))check(s,stack,n,v);
    if((mode&1)&&nq<L&&n<=12){
     int lo=N,hi=0;
     auto &q=store[nq++];q.n=n;q.value=v;
     for(int k=0;k<n;k++){
      int t=stack[k];q.p[k]=t;lo=min(lo,t);hi=max(hi,t);
     }
     q.l=lo;q.r=hi;q.rank=v-.0006*(hi-lo)-.009*n;
    }
   }
  }
  if(n==depth)return;
  for(int j=0;j<count[h]&&num<branch;j++){
   int k=moves[h][j].to;
   if(seen[k]||idx[k]<idx[stack[0]])continue;
   double v=d+gain[h][k];
   if(v< -tol)continue;
   stack[n]=k;link[h]=k;seen[k]=1;
   visit(s,k,n+1,v);seen[k]=0;
  }
 }
 void run(State&s,RNG&rng,double until){
  ++calls;stop=until;high=0.;nq=0;
  unit=.001+38*min(.01,s.invQG);
  auto edge=[&](int a,int b){auto q=junction[a][b];return ((q&524287)*(.001*s.invQG)-(q>>19)*.000002)/unit;};
  for(int i=0;i<=N;i++){
   int l=-1000,r=1000;
   for(int j=i;j<N;j++){
    int v=s.p[j];l=max(l,lo[v]-j);r=min(r,hi[v]-j);
    range[i][j+1]={short(l),short(r)};
   }
   order[i]=i;
   int a=x[i]=i?s.p[i-1]:N,b=y[i]=i<N?s.p[i]:N;
   double z=cost[i]=edge(a,b);
   share[i]=.5*(z+(a==N||b==N?0.:(res[a]-bid[b])/unit));
  }
  for(int i=N;i;i--)swap(order[i],order[rng.range(i+1)]);
  for(int i=0;i<=N;i++){
   idx[order[i]]=i;int q=0,a=x[i];
   for(int j=0;j<=N;j++){
    int b=y[j];
    double e=gain[i][j]=i==j||a==b?-1.e6:edge(a,b)-cost[j]+share[j]-share[i];
    if(e<-.85)continue;
    if(a!=N&&b!=N&&weight[a][b]<-100.)continue;
    double freq=a==N||b==N?0.:netStrength(a,b);
    if((mode&2)&&!freq)continue;
    double score=e+hist*sqrt(freq)-dist*min(2.,abs(i-j)/45.)+jitter*shock[rng.next()&65535];
    if(q==width&&score<=moves[i][q-1].rank)continue;
    int k=min(q,width-1);
    while(k&&moves[i][k-1].rank<score)moves[i][k]=moves[i][k-1],--k;
    moves[i][k]={j,float(score)};q=min(width,q+1);
   }
   count[i]=q;
  }
  for(int i=0;i<=N;i++){
   if(!(i&15)&&elapsed()>stop)break;
   num=0;int a=stack[0]=order[i];seen[a]=1;visit(s,a,1,0.);seen[a]=0;
  }
  if((mode&1)&&nq>1)pair(s);
  if(high>0){s.init(best);offerBest(s);++wins;}
 }
} weave;
LX
