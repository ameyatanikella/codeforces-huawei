#define main solver_main
#include "candidate.cpp"
#undef main
// Minimum cost perfect assignment, followed by an explicit feasible dual evaluation.
static double arr[505][505],du[505],dv[505];
static double match(int n){
 int p[506]={},way[506];double a[506]={},b[506]={};
 for(int i=1;i<=n;++i){
  int j=0;p[0]=i;
  double d[506];fill_n(d,n+1,1e30);
  bool f[506]={};
  do{
   f[j]=true;
   int k=p[j],m=0;double best=1e30;
   for(int t=1;t<=n;t++)if(!f[t]){
    double q=arr[k-1][t-1]-a[k]-b[t];
    if(q<d[t])d[t]=q,way[t]=j;
    if(d[t]<best)best=d[t],m=t;
   }
   for(int t=0;t<=n;t++)if(f[t])a[p[t]]+=best,b[t]-=best;else d[t]-=best;
   j=m;
  }while(p[j]);
  do{int h=way[j];p[j]=p[h];j=h;}while(j);
 }
 double sum=0;
 for(int j=0;j<n;j++)dv[j]=b[j+1],sum+=dv[j];
 for(int i=0;i<n;i++){
  double m=1e30;
  for(int j=0;j<n;j++)m=min(m,arr[i][j]-dv[j]);
  du[i]=m;sum+=m;
 }
 return sum;
}
static double bound(double G){
 slotPrices();
 // Constant cost plus half the independently minimized incident charges.
 ll base2=0;
 for(int u=0;u<N;u++){
  base2+=2*(L0*PIN[u]+O[u]*POUT[u]);
  ll c=0,inc[505];int cnt=0,left=0;
  for(int v=0;v<N;v++)if(v!=u){
   if(isAnc(u,v)||hi[v]<=lo[u])c+=O[v]*PIN[u],left++;
   else {
    c+=O[u]*PIN[v];
    if(!isAnc(v,u)&&lo[v]<hi[u])inc[cnt++]=O[v]*PIN[u]-O[u]*PIN[v];
   }
  }
  sort(inc,inc+cnt);
  for(int k=0;k<lowP[u]-left;++k)c+=inc[k];
  base2+=c-prof[u][lowP[u]];
  for(int k=0;k<N;k++)arr[u][k]=k<lowP[u]||k>highP[u]?1e5:.5*INV_B*prof[u][k];
 }
 double slot=match(N),a[505],b[505];copy_n(du,N,a);copy_n(dv,N,b);
 // Each agent contributes a half-residual to both edges. Slot prices telescope.
 auto reduced=[&](int i,int k){return .25*INV_B*prof[i][k]-.5*(a[i]+b[k]);};
 double z=max(1e-8,Qsum+G);
 for(int i=0;i<N;i++){
  for(int j=0;j<N;j++){
   double c=1e5;
   if(canBeAdj(i,j)){
    int x=max(lowP[i],lowP[j]-1),y=min(highP[i],highP[j]-1);
    for(int k=x;k<=y;k++)c=min(c,reduced(i,k)+reduced(j,k+1));
   }
   arr[i][j]=c-sv(i,j)/z+.002*rv(i,j);
  }
  arr[N][i]=lowP[i]==0?reduced(i,0):1e5;
  arr[i][N]=highP[i]==N-1?reduced(i,N-1):1e5;
 }
 arr[N][N]=1e5;
 double arc=match(N+1),price=.5*INV_B*base2+slot;
 double answer=U?100*z/U*exp((Qsum-z)/z-price-arc):100*exp(-price);
 return min(100.,answer);
}

int main(int argc,char**argv){
 T_START=chrono::steady_clock::now();
 CPU_START=clock();
 CPU_BUDGET=getenv("ROUTE_TL")==nullptr;
 const double TL=atof(envs("ROUTE_TL","4.75"));
 RNG rng(strtoull(envs("ROUTE_RNG","12345"),nullptr,10)*2654435761ULL+1);
 readAll();
 N=(int)readInt();
 L0=readInt();
 B=readInt();
 Qv.resize(N);
 O.resize(N);
 PIN.resize(N);
 POUT.resize(N);
 Qsum=0;
 for(int i=0;i<N;i++){
  Qv[i]=readReal();
  O[i]=readInt();
  PIN[i]=readInt();
  POUT[i]=readInt();
  Qsum+=Qv[i];
 }
 SR.assign((size_t)N*N,0);
 for(size_t i=0;i<(size_t)N*N;i++)SR[i]=min(readMilli(),100000u);
 for(size_t i=0;i<(size_t)N*N;i++)SR[i]|=min(readMilli(),1000u)<<17;
 int M=(int)readInt();
 succ.assign(N,{
 }
 );
 pred.assign(N,{
 }
 );
 for(int e=0;e<M;e++){
  int u=(int)readInt()-1,v=(int)readInt()-1;
  succ[u].push_back(v);
  pred[v].push_back(u);
 }
 lo.resize(N);
 hi.resize(N);
 for(int i=0;i<N;i++){
  lo[i]=(int)readInt()-1;
  hi[i]=(int)readInt()-1;
 }
 U=Qsum+100.0*(N-1);
 INV_B=1.0/(double)B;
 propagateWindows();
 if(argc!=2)return 1;
 printf("%.12f\n",bound(atof(argv[1])));
}
