// Solve a complete assignment on nonadjacent equal-length strings.
// Exclude direct DAG arcs between strings. The remaining constraints are
// unary. For the bill linearize its antisymmetric part around the present
// order. This is exact for any one transposition. Check the nonlinear
// interaction and the full objective on every completed matching.
struct Rematch{
 int plan=0;
 long long draws=0,agents=0,partial=0,success=0,changed=0,deep=0,checked=0,moved=0,improved=0;
 double spent=0,profit=0;
 int place[505],n,len;
 bool marked[505];
 vector<double>wgt;
 double edge(const State&s,int a,int b){
  unsigned x=junction[a][b];
  return (x&524287)*.001*s.invQG-(x>>19)*.000002+(relief.strength?relief.rebate[a][b]:0.);
 }
 int run(State&s,WindowPenalty&w,RNG&r,double frac,double invT,double price,double pressure){
  if(!plan||frac<(plan&128?.45:.05)||frac>(plan&256?.58:.972))return 0;
  ++draws;
  len=plan&1?1:plan&2?2:plan&4?3+r.range(4):1+r.range(4);
  int cap=plan&8?56:plan&16?190:106;n=0;
  fill_n(marked,N,false);
  double weak[505];weak[0]=weak[N]=0;
  auto &p=s.p;
  for(int i=1;i<N;i++)weak[i]=(res[p[i-1]]+bid[p[i]]-edge(s,p[i-1],p[i]))/scal;
  pair<double,int> val[505];
  for(int i=0;i+len<=N;i++)
   val[i]={-r.uni()-(plan&32?0:plan&64?3.:1.)*(weak[i]+weak[i+len]),i};
  sort(val,val+N-len+1);
  for(int j=0;j+len<=N&&n<cap;j++){
   int a=val[j].second;
   bool ok=true;
   for(int k=a;k<a+len;k++)if(marked[p[k]])ok=false;
   if(!ok)continue;
   place[n++]=a;
   for(int k=a;k<a+len;k++){
    int u=p[k];marked[u]=true;
    for(int v:succ[u])marked[v]=true;
    for(int v:pred[u])marked[v]=true;
   }
   if(a)marked[p[a-1]]=true;
   if(a+len<N)marked[p[a+len]]=true;
  }
  if(n<2)return 0;
  sort(place,place+n);
  agents+=n;
  wgt.assign(n*n,-1e15);
  double temp=(plan&512?.52:plan&1024?1.1:plan&2048?1.9:0.)/invT;
  auto&A=s.PO;auto&H=s.PP;
  auto cost=[&](int a,int b){
   ll o=A[a+len]-A[a],h=H[a+len]-H[a];
   return (A[b]+A[b+len]-A[a]-A[a+len])*h-(H[b]+H[b+len]-H[a]-H[a+len])*o;
  };
  auto joins=[&](int a,int b){
   return edge(s,b?p[b-1]:N,p[a])+edge(s,p[a+len-1],b+len<N?p[b+len]:N);
  };
  for(int i=0;i<n;i++){
   int a=place[i],low=0,high=N-len;
   for(int k=a;k<a+len;k++){
    int u=p[k];
    low=max(low,lo[u]-(k-a)-8);
    high=min(high,hi[u]-(k-a)+8);
    for(int v:pred[u])if(s.pos[v]<a)low=max(low,s.pos[v]+1-(k-a));
    for(int v:succ[u])if(s.pos[v]>=a+len)high=min(high,s.pos[v]-1-(k-a));
   }
   for(int j=0;j<n;j++){
    int b=place[j];if(b<low||b>high)continue;
    int pay=0;
    if(!w.freeAll)for(int k=0;k<len;k++)pay+=w.multiplier[p[a+k]]*w.distance(p[a+k],b+k);
    double v=joins(a,b)-.5*cost(a,b)*price*INV_B-pressure*pay;
    if(temp&&i!=j)v+=temp*(coins[r.next()&4095]-1.);
    wgt[i*n+j]=v;
   }
   if((plan&65536)&&wgt[i*n+i]<-1e10)abort();
  }
  vector<int>take=assignment(wgt,n,-1);
  int num=0;ll price2=0;
  vector<int>q=p;
  double reward=0;
  auto&v=relief.rebate;
  for(int j=0;j<n;j++){
   int i=take[j+1]-1;
   if(i==j)continue;
   ++num;
   int a=place[i],b=place[j];
   price2+=cost(a,b);
   copy_n(p.data()+a,len,q.data()+b);
   int left=b?p[b-1]:N,right=b+len<N?p[b+len]:N;
   if(relief.strength)reward+=v[left][p[a]]+v[p[a+len-1]][right]-v[left][p[b]]-v[p[b+len-1]][right];
  }
  if(!num)return 0;
  partial++;
  ll g,e,c=fullCost(q);fullGEi(q,g,e);
  int pay=0;
  if(!w.freeAll)for(int i=0;i<N;i++)pay+=w.multiplier[q[i]]*w.distance(q[i],i);
  double gain=logq(g*.001)-logq(s.G)-.000002*(e-s.Ei)-(c-s.cost)*price*INV_B+reward-pressure*(pay-w.total);
  if(plan&65536){
   int pos[505];fill_n(pos,N,-1);double expected=0;
   for(int i=0;i<N;i++){
    if(pos[q[i]]!=-1||w.distance(q[i],i)>8)abort();
    pos[q[i]]=i;
    for(int id:pred[q[i]])if(pos[id]<0)abort();
    if(i&&relief.strength)expected+=v[q[i-1]][q[i]]-v[p[i-1]][p[i]];
   }
   if(abs(reward-expected)>1e-6||num==2&&price2!=2*(c-s.cost))abort();
   checked++;
  }
  if(tide.at-tide.full[tide.index(c,g,e)]<=32)return 0;
  if(gain+(plan&4096?coins[r.next()&4095]/invT:0.)<=0)return 0;
  double old=BEST_F;
  s.p.swap(q);s.Gi=g;s.Ei=e;s.cost=c;s.rebuild(0,N-1);s.syncGE();
  Move m;m.c=N-1;w.update(s,m,pay-w.total);
  tide.record(s);if(!w.total)offerBest(s);
  success++;changed+=num;moved+=num*len;deep=max(deep,1LL*num);
  if(BEST_F>old)++improved;
  profit+=gain;
  return 1;
 }
} market;
