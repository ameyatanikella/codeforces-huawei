 // For each link, find the highest-value complete path that contains
 // that link. The graph consists of observed transitions between
 // prefix ideals, sampled at several times from this same search.
struct PathCredit {
 static constexpr int Max=96;
 struct Arc{int before,after,x,prev,next;double cost,left,right;};
 Arc arc[505][Max];
 int ends[506][Max],begins[506][Max],count[505],size[506];
 double edge[505][505],top;
 int rows=atoi(envs("READS","48")),mode=atoi(envs("HINT","1"));
 double start=atof(envs("SCOPE",".42")),period=atof(envs("PACE",".095")),
        temp=atof(envs("GWIDTH","1.2")),weight=atof(envs("GUIDANCE",".78")),
        blendAge=atof(envs("RECENT",".44")),now=0;
 void solve(const State&s,const WindowPenalty&w,double price,double pressure){
  int r=min(rows,net.n+1);
  size[0]=1;ends[0][0]=-1;
  uint64_t sets[Max]={};
  int from[Max]={},slot[Max];
  long long units[Max]={};
  int span=max(r-1,int(net.n*blendAge));
  for(int i=1;i<r;i++)slot[i]=net.n-1-(i-1)*span/(r-1);
  for(int k=0;k<N;k++){
   int buckets[256]={};
   uint64_t key[Max];int m=0,h=0;
   fill_n(begins[k],size[k],-1);
   for(int i=0;i<r;i++){
    int x=i?net.p[slot[i]][k]:s.p[k],u=from[i];
    sets[i]^=net.key[x];unsigned b=(sets[i]*0x9e3779b97f4a7c15ULL)>>56;
    while(buckets[b]&&key[buckets[b]-1]!=sets[i])b=(b+1)&255;
    if(!buckets[b]){key[h]=sets[i];ends[k+1][h]=-1;buckets[b]=++h;}
    int v=from[i]=buckets[b]-1;
    // A pair of source and destination ideals has just one new job.
    int t=ends[k+1][v];
    while(t>=0&&arc[k][t].before!=u)t=arc[k][t].prev;
    if(t<0){
     double cost=price*units[i]*PIN[x]*INV_B+pressure*w.multiplier[x]*WindowPenalty::distance(x,k);
     arc[k][m]={u,v,x,ends[k+1][v],begins[k][u],cost,-1e90,-1e90};
     ends[k+1][v]=begins[k][u]=m++;
    }
    units[i]+=O[x];
   }
   size[k+1]=h;count[k]=m;
   auto link=[&](int a,int b){
    uint32_t q=junction[a][b];
    return (q&524287)*.001*s.invQG-(q>>19)*.000002;
   };
   for(int i=0;i<m;i++){
    Arc&x=arc[k][i];
    if(!k)x.left=0;
    for(int j=ends[k][x.before];j>=0;j=arc[k-1][j].prev){
     Arc&p=arc[k-1][j];
     x.left=max(x.left,p.left+link(p.x,x.x));
    }
    x.left-=x.cost;
   }
  }
  for(int i=0;i<N;i++)fill_n(edge[i],N,-1e90);
  top=-1e90;
  for(int k=N-1;k>=0;k--)for(int i=0;i<count[k];i++){
   Arc&p=arc[k][i];
   if(k==N-1){
    p.right=0;top=max(top,p.left);continue;
   }
   for(int j=begins[k+1][p.after];j>=0;j=arc[k+1][j].next){
    Arc&q=arc[k+1][j];
    uint32_t d=junction[p.x][q.x];
    double f=q.right-q.cost+(d&524287)*.001*s.invQG-(d>>19)*.000002;
    p.right=max(p.right,f);
    double &best=edge[p.x][q.x];
    best=max(best,p.left+f);
   }
  }
 }
 void priceLinks(const State&s,const WindowPenalty&w,double price,double pressure,double fraction,double heat){
  if(!mode||fraction<start||fraction<now||net.n<2)return;
  now=fraction+period;
  solve(s,w,price,pressure);
  double den=temp*heat;
  for(int u=0;u<N;u++)for(int v:preferred[u]){
   double ratio=(top-edge[u][v])/den;
   double x=ratio>=16?0.:exp(-max(0.,ratio));
   if(mode==2)x=(x>.999999);
   if(mode==3)x=(ratio<16);
   if(mode==4)x=4*x*(1-x);
   pathRank[u][v]=weight*x;
  }
 }
} guidePath;
