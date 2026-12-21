// Price the opportunity cost of requiring one arc in the optimum
// assignment. The end symbol supplies the first and absorbs the last
// vertex. Relaxing connectivity gives a ranking, never an output route.
struct Sextant{
 static constexpr int L=505;
 int mode=0,n=0;
 double a[L][L],r[L],c[L],slack[L],unit=0;
 int row[L],col[L],via[L];bool seen[L];
 float dist[L][L],loss[L][L];
 double spent=0,lower=0,maxerr=0,mean=0;
 int times=0;
 void solve(){
  // Rows and columns are numbered from one, slot zero is a workspace.
  fill_n(r,n+1,0.);fill_n(c,n+1,0.);fill_n(row,n+1,0);
  for(int i=1;i<=n;i++){
   row[0]=i;int at=0;fill_n(seen,n+1,false);fill_n(slack,n+1,1e40);
   do{
    seen[at]=true;
    int k=row[at],best=0;double step=1e40;
    for(int j=1;j<=n;j++)if(!seen[j]){
     double q=a[k][j]-r[k]-c[j];
     if(q<slack[j])slack[j]=q,via[j]=at;
     if(slack[j]<step||(!row[j]&&slack[j]==step))step=slack[j],best=j;
    }
    for(int j=0;j<=n;j++){
     if(seen[j])r[row[j]]+=step,c[j]-=step;
     else slack[j]-=step;
    }
    at=best;
   }while(row[at]);
   do{int j=via[at];row[at]=row[j];at=j;}while(at);
  }
  for(int j=1;j<=n;j++)col[row[j]]=j;
 }
 void run(double t){
  mode=atoi(envs("MODE","0"));
  if(N<50||mode&1)return;
  double begin=elapsed();
  n=N+1;unit=.001+38*min(t,.01);
  for(int i=0;i<n;i++)for(int j=0;j<n;j++){
   double v=i==N?(j<N&&lo[j]==0?0.:5.):j==N?(hi[i]==N-1?0.:5.):weight[i][j]<-1e5?5.:-weight[i][j];
   if(i<N&&j<N&&v<1.&&tax[i][j]<1.){
    if(mode&2)v-=toll*tax[i][j];
    if(mode&4)v+=.28*tax[i][j];
   }
   a[i+1][j+1]=v;
  }
  solve();++times;
  double radius=unit*(mode&8?.055:mode&16?.42:.16);
  for(int i=1;i<=n;i++)for(int j=1;j<=n;j++){
   int k=col[j];
   double d=a[i][k]-r[i]-c[k];
   if(mode&32768){
    maxerr=max(maxerr,i==j?abs(d):-d);
    if(d<-1e-8||(i==j&&d>1e-8))abort();
   }
   dist[i][j]=float(clamp(d,0.,radius));
  }
  // Each row j holds the least additional price of taking a column
  // from row i indirectly. The cycle for i -> match(j) then uses j -> i.
  if(!(mode&32))for(int k=1;k<=n;k++){
   const float*src=dist[k];
   for(int i=1;i<=n;i++){
    float x=dist[i][k];if(x>=radius||k==i)continue;
    float*dest=dist[i];
    for(int j=1;j<=n;j++)dest[j]=min(dest[j],x+src[j]);
   }
  }
  for(int i=0;i<N;i++){
   for(int j=0;j<N;j++){
    double v=a[i+1][j+1]-r[i+1]-c[j+1];
    double y=dist[row[j+1]][i+1];
    loss[i][j]=float(clamp(v+y,0.,unit*3));
    if(mode&64)loss[i][j]=float(y);
   }
  }
  if(mode&128){
   double z=mode&256?.85:.42;
   double m=0.;
   for(int i=0;i<N;i++)m+=res[i]+r[i+1];
   m/=N;
   for(int i=0;i<N;i++){
    res[i]+=z*clamp(m-r[i+1]-res[i],-.52*unit,.52*unit);
    bid[i]+=z*clamp(-m-c[i+1]-bid[i],-.52*unit,.52*unit);
   }
  }
  lower=-c[0];spent+=elapsed()-begin;
 }
 double key(int u,int v,double raw)const{
  if(mode&512)return raw;
  double z=mode&1024?.32:mode&2048?1.46:.75;
  if(mode&4096)z=-z;
  return raw-z*loss[u][v];
 }
 void show(){fprintf(stderr,"sextant %d %.6f %.8f %.9f\\n",times,spent,lower,maxerr);}
} sextant;
