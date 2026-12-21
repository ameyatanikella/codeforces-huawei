// Finite-temperature matching on directed links. An extra row and
// column provide a start and end. Clamp scaling factors to tolerate
// sparse supports, then restore the old price scale before mixing.
static void balance(double t,double mix,int passes){
 static double K[505][505];
 double mx[505]={},a[505],b[505],c[505],d[505];
 fill_n(b,N+1,1.);
 for(int i=0;i<=N;i++){
  if(i<N)for(int j=0;j<N;j++)mx[i]=max(mx[i],weight[i][j]);
  for(int j=0;j<=N;j++){
   double v=(i==N||j==N?0:weight[i][j])-mx[i];
   K[i][j]=v<-40*t?0.:exp(v/t);
  }
 }
 K[N][N]=0;
 for(int z=0;z<passes;z++){
  fill_n(c,N+1,0.);
  for(int i=0;i<=N;i++){
   double v=0;
   for(int j=0;j<=N;j++)v+=K[i][j]*b[j];
   a[i]=1./max(v,1e-13);
   for(int j=0;j<=N;j++)c[j]+=a[i]*K[i][j];
  }
  for(int j=0;j<=N;j++)b[j]=1./max(c[j],1e-13);
 }
 for(int i=0;i<N;i++)c[i]=mx[i]-t*log(a[i]),d[i]=-t*log(b[i]);
 auto adjust=[&](double*v,double*q){
  double shift=0;
  for(int i=0;i<N;i++)shift+=q[i]-v[i];
  for(int i=0;i<N;i++)q[i]+=mix*clamp(v[i]+shift/N-q[i],-4*t,4*t);
 };
 adjust(c,res);adjust(d,bid);
}
