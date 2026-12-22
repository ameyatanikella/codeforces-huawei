// Fix a set of gap positions. Every feasible reordering of their
// intervening pieces is eligible, independent of displacement or length.
// The bill and the linearized edge value have separate optimistic bounds.
struct Carve{
 static constexpr int K=16;
 int m,b[K],own[505],lo0[K],hi0[K],need[K],len[K],route[K],choice[K],order[K][K];
 int add[K][K],risk[K][K];
 ll pay[K][K],base;
 double penalty[K][K],best,G;
 int nodes,limit;
 DIAG
 void extend(int tail,int left,int slot,ll cost,int gain,int danger,double upper){
  if(++nodes>limit)return;
  if(!left){
   if(cost>B)return;
   int q=gain+add[tail][m],r=danger+risk[tail][m];
   double v=logq(G+.001*q)-logq(G)-(cost-base)*INV_B-r*.000002;
   if(v>best){
    best=v;copy_n(route,m,choice);
   }
   return;
  }
  int count=__builtin_popcount(unsigned(left));
  int depth=m-count;
  for(int a=0;a<m;a++){
   int j=order[tail][a];
   double slack=upper-penalty[tail][j];
   if(slack<=best+1.e-14||nodes>limit)break;
   if(!(left>>j&1)||(left&need[j])||slot<lo0[j]||slot>hi0[j])continue;
   int rest=left^(1<<j);
   ll inc=0;
   int mask=rest;
   for(;mask;mask&=mask-1){
    int k=__builtin_ctz(unsigned(mask));
    if(slot+len[j]>hi0[k])break;
    inc+=pay[j][k];
   }
   if(mask||cost+inc>B||slack-inc*INV_B<=best+1.e-14)continue;
   route[depth]=j;
   extend(j+1,rest,slot+len[j],cost+inc,gain+add[tail][j],danger+risk[tail][j],slack-inc*INV_B);
  }
 }
 double solve(const State&s,int cap){
  best=0.;base=s.cost;G=s.G;nodes=0;limit=cap;
  if(Qsum+G<1.||U<=0)return 0.;
  ll out[K],price[K],lower=0;
  for(int i=0;i<m;i++){
   int a=b[i],z=b[i+1];len[i]=z-a;
   out[i]=s.PO[z]-s.PO[a];price[i]=s.PP[z]-s.PP[a];
   need[i]=0;lo0[i]=b[0];hi0[i]=b[m]-len[i];
   for(int j=a;j<z;j++){
    int x=s.p[j];own[x]=i;
    lo0[i]=max(lo0[i],lo[x]+a-j);hi0[i]=min(hi0[i],hi[x]+a-j);
    for(int v:pred[x])if(s.pos[v]>=b[0]&&s.pos[v]<a)need[i]|=1<<own[v];
   }
   for(int j=0;j<i;j++){
    if(lo0[i]+len[i]>hi0[j])need[i]|=1<<j;
   }
   for(int j=i-1;j>=0;j--)if(need[i]>>j&1)need[i]|=need[j];
   for(int j=0;j<i;j++){
    ll d=(need[i]>>j&1)?0:out[i]*price[j]-out[j]*price[i];
    lower+=min(0LL,d);
    pay[i][j]=max(0LL,d);pay[j][i]=max(0LL,-d);
   }
  }
  double p[K]={},q[K]={},w[K][K];
  // Outgoing gap t is consumed just before placing piece j.
  // The final gap supplies a fixed destination after the last piece.
  for(int i=0;i<=m;i++){
   int x=s.at(b[i]-1);
   auto old=sr(x,s.at(b[i]));
   for(int j=0;j<=m;j++){
    auto h=sr(x,s.at(b[j]));
    int g=add[i][j]=int(h&131071)-int(old&131071);
    int r=risk[i][j]=int(h>>17)-int(old>>17);
    w[i][j]=(i==j+1||(!i&&j==m))?-1e6:g*.001*s.invQG-.000002*r;
   }
  }
  for(int it=0;it<2;it++){
   for(int i=0;i<=m;i++){
    p[i]=-1e9;
    for(int j=0;j<=m;j++)p[i]=max(p[i],w[i][j]-q[j]);
   }
   for(int j=0;j<=m;j++){
    q[j]=-1e9;
    for(int i=0;i<=m;i++)q[j]=max(q[j],w[i][j]-p[i]);
   }
  }
  double ub=-lower*INV_B;
  for(int i=0;i<=m;i++)ub+=p[i]+q[i];
  if(ub<1.e-14)return 0.;
  for(int i=0;i<=m;i++)for(int j=0;j<m;j++){
   double c=penalty[i][j]=p[i]+q[j]-w[i][j];
   int t=j;while(t&&penalty[i][order[i][t-1]]>c)order[i][t]=order[i][t-1],--t;
   order[i][t]=j;
  }
  extend(0,(1<<m)-1,b[0],base+lower,0,0,ub);
  return best;
 }
 vector<int> build(const State&s,const int *r)const{
  vector<int>v=s.p;auto it=v.begin()+b[0];
  for(int j=0;j<m;j++){
   int k=r[j];it=copy(s.p.begin()+b[k],s.p.begin()+b[k+1],it);
  }
  return v;
 }
 PICK
 AUDIT
} carve;
