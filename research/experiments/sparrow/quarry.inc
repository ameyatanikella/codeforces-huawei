// Forcing a new assignment edge displaces its previous owner. Recover
// the cheapest alternating path back to the original row. Each arc of
// that path pays for diverting one row to the next row's column.
struct Quarry{
 int mode=0;
 float margin[505][505]{};
 double elapsedBuild=0;
 long changes=0;
 double mix()const{return mode&32?-.32:mode&16?.81:mode&512?.21:.46;}
 void build(const vector<double>&w,const vector<int>&take,int n){
  static double dist[505][512];
  for(int i=0;i<n;i++)for(int j=0;j<n;j++)
   dist[i][j]=w[n*i+take[i]]-w[n*i+take[j]];
  for(int k=0;k<n;k++){
   dist[k][k]=0;
   for(int i=0;i<n;i++)if(i!=k){
    double x=dist[i][k];
    if(x>1.e6)continue;
    for(int j=0;j<n;j++)dist[i][j]=min(dist[i][j],x+dist[k][j]);
   }
  }
  for(int i=0;i<n;i++){
   double low=1.e9;
   for(int j=0;j<n;j++)if(i!=j){
    int v=take[j];
    double q=max(0.,w[n*i+take[i]]-w[n*i+v]+dist[j][i]);
    low=min(low,q);
    margin[i][v]=float(q/QG_EST);
   }
   margin[i][take[i]]=float((mode&64?0.:-low)/QG_EST);
  }
 }
 void start(const vector<double>&w,const vector<int>&take,int n){
  mode=atoi(envs("MODE","0"));
  if((mode&8192)||N<50)return;
  double tick=elapsed();
  if(mode&128){
   vector<double>cost=w;
   for(int i=0;i<N;i++)for(int j=0;j<N;j++)if(cost[i*n+j]>-1.e6)
    cost[i*n+j]-=.15*QG_EST*tax[i][j];
   auto v=assignment(cost,n,-1);
   vector<int>t(n);
   for(int i=1;i<=n;i++)t[v[i]-1]=i-1;
   build(cost,t,n);
  }else build(w,take,n);
  elapsedBuild=elapsed()-tick;
 }
 inline double gap(int i,int j,double current,double unit)const{
  double a=margin[i][j];
  if(a>1.||N<50)return current;
  return current+mix()*clamp(a-current,-.76*unit,.76*unit);
 }
 void show(long it,long ac){
  fprintf(stderr,"quarry %d %ld %ld %.8f %ld\n",mode,it,ac,elapsedBuild,changes);
 }
} quarry;
