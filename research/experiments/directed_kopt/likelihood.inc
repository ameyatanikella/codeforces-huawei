// Recurrent adjacency probability trained on independently solved
// synthetic schedules. These values guide search, never the answer.
struct Likelihood{
 int mode=0;
 float chance[505][505]={};
 double peak=0;
 void init(){
  if(!mode||N<50)return;
  double t=elapsed();
  static Calendar b;
  b.prepare();
  static constexpr double coef[Calendar::K]={COEFFICIENTS};
  for(int i=0;i<N;i++)for(int j=0;j<N;j++)if(weight[i][j]>-100.){
   auto x=b.describe(i,j);double z=0;
   for(int c=0;c<Calendar::K;c++)z+=coef[c]*x[c];
   double p=mode&128?x[18]:1./(1.+exp(-z));
   if(mode&64)p=sqrt(p);
   if(mode&256)p=max(-1.,log(max(.00001,p))*.2);
   if(mode&512)p*=1-p;
   if(mode&2048)p=min(.46,p);
   if(mode&4096)p-=x[18];
   chance[i][j]=p;
  }
  peak=elapsed()-t;
 }
 double value(int u,int v)const{
  double p=mirrored?chance[v][u]:chance[u][v];
  return (mode&8?-1.:1.)*(mode&16?.42:mode&32?2.16:1.)*p;
 }
 void bias(double frac,double unit,float rebate[][505])const{
  if(!(mode&1))return;
  double slope=unit*.086*clamp(((mode&1024?.62:.945)-frac)*5.4,0.,1.);
  for(int i=0;i<N;i++)for(int j=0;j<N;j++)rebate[i][j]+=float(slope*value(i,j));
 }
} likely;
