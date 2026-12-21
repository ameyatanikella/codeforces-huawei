// Project onto pieces of any length, preserving each internally. Admit
// every order whose prefix of k pieces differs from the current prefix
// by at most one missing and one extra piece, subject to y-x <= reach.
// A displaced pair (x,y) is enough to recover the exact number of agents,
// tokens and outstanding prerequisites. The last piece is also retained.
// This is a longest path DP for the tangent of the log term at s.G.
// Check the original objective, full budget and feasibility before commit.
struct Ford{
 static constexpr int MAX=505;
 static constexpr double BAD=-1e60;
 struct Unit{int a,b,n,lo,hi,last;ll out,pay;};
 Unit f[MAX];
 int belong[MAX],m=0,width=0,mode=0;
 unsigned char edge[MAX][MAX];
 double w[MAX][MAX],unit,price,precise;
 int order[MAX];
 struct Ways{double same,extra,delay;};
 struct From{short same,extra,delay;};
 Ways layer[2][MAX][MAX];
 double normal[MAX][MAX];short prior[MAX][MAX];
 int offset[MAX],stride[MAX];
 vector<From> how;
 ll jobs=0,cells=0,fixed=0,gains=0,agents=0,checks=0;
 double tangent=0,benefit=0;
 int maxLength=0;
 int id(int k,int x,int y)const{return offset[k]+(k-1-x)*stride[k]+y-k;}
 void split(const State&s,const int*cuts,int n,int h){
  m=n;width=min(h,m);
  for(int i=0;i<m;i++){
   auto &z=f[i];z.a=cuts[i];z.b=cuts[i+1];z.n=z.b-z.a;
   z.out=s.PO[z.b]-s.PO[z.a];z.pay=s.PP[z.b]-s.PP[z.a];
   z.lo=0;z.hi=N-z.n;z.last=-1;
   for(int j=z.a;j<z.b;j++){
    int u=s.p[j];belong[u]=i;
    z.lo=max(z.lo,lo[u]-(j-z.a));z.hi=min(z.hi,hi[u]-(j-z.a));
   }
   fill_n(edge[i],m,0);
   for(int j=0;j<m;j++){
    int u=s.p[cuts[j+1]-1],v=s.p[z.a];
    w[i][j]=sv(u,v)*s.invQG-.002*rv(u,v);
   }
   w[i][m]=w[m][i]=0;
  }
  f[m].a=N;
  for(int u=0;u<N;u++)for(int v:succ[u]){
   int i=belong[u],j=belong[v];if(i==j)continue;
   edge[i][j]=1;f[j].last=max(f[j].last,i);
  }
  int count=0;
  for(int k=1;k<=m;k++){
   offset[k]=count;stride[k]=min(width,m-k);
   count+=min(k,width)*stride[k];
  }
  if(how.size()<size_t(count))how.resize(count);
 }
 // Evaluate the incoming arcs. X is the last piece recovered from
 // behind the frontier, leaving k-1 as the new lagging piece.
 inline double step(int k,int x,int y,int z,int start,ll out,short&back){
  const auto &a=f[z];
  if(start<a.lo||start>a.hi)return BAD;
  double t;int j;
  const double*cost=w[z];
  if(x==k){
   if(!k)t=0,j=m;
   else{
    j=k-1;t=normal[k][j]+cost[j];
    for(int i=max(0,k-1-width);i<k-1;i++){
     double q=normal[k][i]+cost[i];if(q>t)t=q,j=i;
    }
   }
  }else{
   auto row=layer[k&1];j=y;t=row[x][y].extra+cost[y];
   if(x==k-1){
    for(int i=max(0,y-width);i<k-1;i++){
     double q=row[i][y].delay+cost[i];if(q>t)t=q,j=i;
    }
   }else{
    double q=row[x][y].same+cost[k-1];if(q>t)t=q,j=k-1;
   }
  }
  back=j;
  return t-out*a.pay*price;
 }
 double value(const State&s,const int*v)const{
  double h=0;ll sum=0;int a=m;
  for(int j=0;j<m;j++){
   int u=v[j];h+=w[u][a]-sum*f[u].pay*price;
   sum+=f[u].out;a=u;
  }
  return h;
 }
 bool allowed(const int*v)const{
  int used[MAX]={},extra=0,t=0;
  for(int j=0;j<m;j++){
   int u=v[j];if(used[u]||t<f[u].lo||t>f[u].hi)return false;
   for(int i=0;i<u;i++)if(edge[i][u]&&!used[i])return false;
   used[u]=1;t+=f[u].n;
   int x=-1,y=-1;extra=0;
   for(int i=0;i<=j;i++)if(!used[i])x=i,extra++;
   for(int i=j+1;i<m;i++)if(used[i])y=i;
   if(extra>1||y-x>width)return false;
  }
  return true;
 }
 void verify(const State&s,double truth){
  if(!allowed(order)||abs(value(s,order)-truth)>1e-9)abort();
  if(m<=9&&(mode&32768)){
   int test[MAX];iota(test,test+m,0);
   double v=BAD;
   do{if(allowed(test))v=max(v,value(s,test));}while(next_permutation(test,test+m));
   if(abs(v-truth)>1e-9){fprintf(stderr,"ford %.14g %.14g %d %d\n",truth,v,m,width);abort();}
   checks++;
  }
 }
 double solve(const State&s,double rate,double until){
  price=rate*INV_B;
  double base=0,best=0;int end=0,last=-1;
  int k=0;
  for(;k<m;k++){
   if((k&3)==0&&elapsed()>until)break;
   int t=k+1,here=f[k].a;
   ll po=s.PO[here];
   auto dst=layer[t&1];
   base+=w[k][k?k-1:m]-po*f[k].pay*price;
   for(int x=max(0,k-width);x<=k;x++){
    int start=here+f[k].n-f[x].n;
    ll out=po+f[k].out-f[x].out;
    double r=step(k,x,k,x,start,out,prior[t][x]);
    normal[t][x]=r;
    double gain=r-base+w[t][x]-w[t][k];
    if(gain>best)best=gain,end=t,last=x;
    int lim=min(m-1,x+width);cells+=max(0,lim-k);
    for(int y=t;y<=lim;y++){
     auto &c=dst[x][y];auto &p=how[id(t,x,y)];
     // Emit y before its original slot. Pieces [0,k] except x
     // have been placed, with k itself absent on a neutral prefix.
     c.extra=f[y].last<=k&&!edge[x][y]?step(k,x,k,y,start,out,p.extra):BAD;
     if(x==k){c.same=c.delay=BAD;continue;}
     int h=here+f[y].n-f[x].n;
     ll tokens=po+f[y].out-f[x].out;
     c.same=edge[x][k]?BAD:step(k,x,y,k,h,tokens,p.same);
     c.delay=step(k,x,y,x,h,tokens,p.delay);
    }
   }
  }
  ++jobs;
  iota(order,order+m,0);
  if(k==m)++fixed;
  if(end){
   int a=-1,b=-1,u=last;
   for(int t=end;t>0;t--){
    if(u>=m||u<0)abort();
    order[t-1]=u;
    if(a<0){int v=prior[t][u];if(u<t-1)a=u,b=t-1;u=v;}
    else if(u==b){
     u=how[id(t,a,b)].extra;
     if(a==t-1)a=b=-1;else b=t-1;
    }else if(u==t-1)u=how[id(t,a,b)].same;
    else{
     if(a!=t-1||u>=a)abort();
     a=u;u=how[id(t,a,b)].delay;
    }
   }
  }
  if(k==m&&(mode&32768))verify(s,base+best);
  return best;
 }
 bool tryOnce(State&s,double until){
  double rate=1.;
  for(int attempt=0;attempt<3;attempt++){
   double z=solve(s,rate,until);tangent+=z;
   if(z<1e-12)return false;
   vector<int>p; p.reserve(N);
   int carry=0,left=N,right=-1;
   for(int i=0;i<m;i++){
    auto g=f[order[i]];
    if(i!=order[i])left=min(left,i),right=max(right,i);
    for(int j=g.a;j<g.b;j++){p.push_back(s.p[j]);carry+=p.size()!=size_t(j+1);}
   }
   if(!validOrder(p))abort();
   if(fullCost(p)>B){rate=attempt?2.6:1.37;if(elapsed()<until)continue;return false;}
   double diff=scoreF(p)-s.F();
   if(diff<=1.e-12)return false;
   maxLength=max(maxLength,right-left+1);
   benefit+=diff;gains++;agents+=carry;
   s.init(p);offerBest(s);return true;
  }
  return false;
 }
 void partition(const State&s,RNG&r,int n,int h){
  int cuts[MAX];cuts[0]=0;cuts[n]=N;
  if(n==N){iota(cuts,cuts+N+1,0);split(s,cuts,n,h);return;}
  unit=.001+38*min(.01,s.invQG);
  pair<double,int>rank[MAX];
  for(int k=1;k<N;k++){
   int a=s.p[k-1],b=s.p[k];
   double debt=(res[a]+bid[b]-sv(a,b)*s.invQG+.002*rv(a,b))/unit;
   double key=(mode&1024?0.:mode&2048?.32:1.)*clamp(debt,-.2,.7);
   double u=(r.range(65536)+.5)/65536.;
   key-=(mode&4096?.075:.19)*log(-log(u));
   rank[k-1]={-key,k};
  }
  nth_element(rank,rank+n-1,rank+N-1);
  for(int i=1;i<n;i++)cuts[i]=rank[i-1].second;
  sort(cuts,cuts+n+1);split(s,cuts,n,h);
 }
 void run(State&s,RNG&r,double until){
  mode=atoi(envs("MODE","0"));
  int n=min(N,mode&1?47:mode&2?87:mode&4?155:mode&8?253:N);
  int reach=mode&16?6:mode&32?14:mode&64?28:mode&128?65:mode&256?113:mode&512?187:N;
  while(elapsed()<until){
   partition(s,r,n,reach);
   bool changed=tryOnce(s,until);
   if(n==N&&!changed)break;
  }
  fprintf(stderr,"ford %lld %lld %lld %lld %lld %lld %d %.9g %.9g\n",jobs,cells,fixed,gains,agents,checks,maxLength,tangent,benefit);
 }
};
