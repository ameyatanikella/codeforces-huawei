// Allow each job to choose a landing region under the incumbent context.
// Balance regional occupancy. Adjacent agents compete for a common region.
static void regions(const State&s,double temp,double rate){
 constexpr int J=24;
 double a[505][J],mass[J],b[J];fill_n(b,J,1.);
 for(int u=0;u<N;u++){
  double base=1e80;
  for(int j=0;j<J;j++){
   int l=j*N/J,h=(j+1)*N/J-1;
   int k=clamp((l+h+1)/2,lo[u],hi[u]);
   double f=lo[u]>h||hi[u]<l?1e70:(PIN[u]*s.PO[k]-O[u]*s.PP[k])*INV_B;
   a[u][j]=f;base=min(base,f);
  }
  for(double&x:a[u])x=x-base>36*temp?0:exp((base-x)/temp);
 }
 for(int t=0;t<9;t++){
  fill_n(mass,J,0.);
  for(int u=0;u<N;u++){
   double sum=0.;
   for(int j=0;j<J;j++)sum+=a[u][j]*b[j];
   double q=1/max(sum,1.e-20);
   for(int j=0;j<J;j++){
    double p=q*a[u][j]*b[j];
    mass[j]+=p;
    if(t==8)a[u][j]=sqrt(p);
   }
  }
  for(int j=0;j<J;j++)b[j]=clamp(b[j]*(((j+1)*N/J-j*N/J)/max(.05,mass[j])),1.e-9,1.e9);
 }
 for(int u=0;u<N;u++)for(int v=0;v<u;v++){
  double joint=0.;
  for(int j=0;j<J;j++)joint+=a[u][j]*a[v][j];
  double penalty=rate*(1-joint);
  weight[u][v]-=penalty;weight[v][u]-=penalty;
 }
}
