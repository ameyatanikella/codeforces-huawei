struct Joint{
 struct Back{double f;int link,prev,tail;};
 Back arc[505*505+1];
 int count,n,r0,l0;
 int A[505],next[506],before[506],head[506];
 ll runs=0,scans=0,valid=0,records=0,recur=0,wide=0,moved=0;
 int span=atoi(envs("SPAN","500")),order=atoi(envs("ORDER","0")),pick=atoi(envs("PICK","0"));
 double start=atof(envs("START","0")),noise=atof(envs("SHIFT","0"));
 bool rev;
 double slope;
 vector<int> solution;
 double edge(int a,int b)const{
  uint32_t e=rev?junction[b][a]:junction[a][b];
  return (e&524287)*slope-(e>>19)*.000002;
 }
 void write(int dest,int u,double val,int parent){
  if(val < -1.e20)return;
  arc[count]={val,head[dest],parent,u};head[dest]=count++;
 }
 double solve(const State&s,int l,int r,const int*P,const int*Q,bool reverse){
  ++runs;
  rev=reverse;l0=l;r0=r;n=r-l;
  slope=.001*s.invQG;
  int a=l?s.p[l-1]:N,b=r<N?s.p[r]:N;
  if(rev)swap(a,b);
  int u=N;
  fill_n(head,N+1,-1);
  for(int i=0;i<n;i++){
   A[i]=P[rev?n-1-i:i];
   int v=Q[rev?n-1-i:i];
   next[u]=v;before[v]=u;u=v;
  }
  next[u]=N;before[N]=u;count=0;
  write(next[N],a,0,-1);
  ll sum=0;
  for(int i=0;i<n;i++){
   int u=A[i],t=i;
   ll po=sum;
   sum+=rev?PIN[u]:O[u];
   for(int v=next[N];;v=next[v],++t){
    int h=head[v];head[v]=-1;scans++;
    int k=rev?r-1-t:l+t;
    if(h!=-1){
     bool onU=lo[u]<=k&&k<=hi[u];
     bool onV=v!=u&&lo[v]<=k&&k<=hi[v];
     double x=-1.e50,y=x;int px=-1,py=-1;
     for(;h!=-1;h=arc[h].link){
      const auto &p=arc[h];
      if(onU){
       double g=p.f+edge(p.tail,u);
       if(g>x)x=g,px=h;
      }
      if(onV){
       double g=p.f+edge(p.tail,v);
       if(g>y)y=g,py=h;
      }
     }
     if(px>=0)write(u==v?next[v]:v,u,x-po*(rev?O[u]:PIN[u])*INV_B,px);
     if(py>=0)write(next[v],v,y-po*(rev?O[v]:PIN[v])*INV_B,py);
    }
    if(u==v)break;
    po+=rev?PIN[v]:O[v];
   }
   next[before[u]]=next[u];
   before[next[u]]=before[u];
  }
  recur+=count;
  double high=-1.e50;int last=-1;
  for(int h=head[N];h!=-1;h=arc[h].link){
   double f=arc[h].f+edge(arc[h].tail,b);
   if(f>high)high=f,last=h;
  }
  if(last<0){solution.clear();return high;}
  valid++;
  solution=s.p;
  for(int k=n-1;k>=0;k--){
   if(last<=0)abort();
   solution[rev?r-1-k:l+k]=arc[last].tail;last=arc[last].prev;
  }
  if(last!=0)abort();
  return high;
 }
 void optimize(State&s,RNG&rng,double stop){
  if(net.n<1)return;
  int x[505],y[505];
  while(elapsed()<stop){
   int m=min(span,N);
   if(span<500)m=m/2+rng.range(m+1);
   m=max(2,min(m,N));
   int l=rng.range(N-m+1),r=l+m;
   auto select=[&](int*out,int id){
    int j=0;
    if(id<0)copy_n(s.p.data()+l,m,out);
    else for(int k=0;k<N;k++){
     int v=net.p[id][k];
     if(l<=s.pos[v]&&s.pos[v]<r)out[j++]=v;
    }
   };
   auto gen=[&](){
    int z=min(net.n-1,int(net.n*start));
    int i=rng.range(net.n-z);
    if(pick==1)i=min(i,rng.range(net.n-z));
    if(pick==2)i=max(i,rng.range(net.n-z));
    return z+i;
   };
   int j=gen();
   int h=order==1?gen():order==2?clamp(j+int((rng.uni()-.5)*net.n*.1),0,net.n-1):-1;
   select(x,h);select(y,j);
   solve(s,l,r,x,y,rng.range(2));
   if(solution.empty()||solution==s.p)continue;
   if(!validOrder(solution))abort();
   if(fullCost(solution)<=B&&scoreF(solution)>s.F()+1.e-12){
    int moved0=0,dist=0;
    for(int k=l;k<r;k++){int u=solution[k];moved0+=s.at(s.pos[u]+1)!=(k+1<N?solution[k+1]:-1);dist=max(dist,abs(k-s.pos[u]));}
    records++;moved+=moved0;wide+=dist>25;
    s.init(solution);offerBest(s);
   }
  }
 }
} joint;
