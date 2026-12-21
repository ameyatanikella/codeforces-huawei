// Capacity prices of the directed links. An extra row and column cover
// starting and finishing. Cost terms are only for proposal generation.
static double softK[505][505],tempK,mixK,blK;
static void balance(double t){
 double T=tempK*(.001+38*t);
 double A[505]={},D[505]={};
 for(int i=0;i<=N;i++){
  for(int j=0;j<=N;j++){
   double x=i==N||j==N?0:weight[i][j];
   softK[i][j]=x<-.5?0:exp(clamp(x/T,-32.,32.));
  }
  D[i]=1;
 }
 for(int pass=0;pass<9;++pass){
  double y[505]={};
  for(int i=0;i<=N;i++){
   double s=0;
   for(int j=0;j<=N;j++)s+=D[j]*softK[i][j];
   double x=A[i]=1./max(1e-30,s);
   for(int j=0;j<=N;j++)y[j]+=x*softK[i][j];
  }
  for(int j=0;j<=N;j++)D[j]=1./max(1e-30,y[j]);
 }
 double off=0;
 for(int i=0;i<N;i++)off+=log(A[i]/D[i]);
 off*=T/(2*N);
 for(int i=0;i<N;i++){
  res[i]+=mixK*(off-T*log(A[i])-res[i]);
  bid[i]+=mixK*(-off-T*log(D[i])-bid[i]);
 }
}
