// A row price and a column price cancel on every three-cut exchange.
// Store the reduced value with the original integral gain and risk.
// One fetch supplies a bound for screening, the raw totals, and an
// estimate of how expensive the newly formed connection would be.
struct Grain{
 using T=uint64_t;
 alignas(64) T terms[505*505];
 int width=505,policy=0;
 double slope=0,unit=0,slack=0;
 bool flip=false,on=false;
 int credit=0;
 void init(int m){
  policy=m;width=N+1;slope=0;credit=m&3;
 }
 inline T get(int x,int y)const{return terms[x*width+y];}
 inline double loss(T t)const{return -unit*int32_t(t>>32);}
 void build(const State&s){
  flip=mirrored;on=relief.strength>0.;
  slope=.001*s.invQG;
  unit=max(.002,100000*slope)*0x1p-23;
  double mg=1./unit;
  double a[505],b[505];
  for(int i=0;i<=N;i++){
   a[i]=i==N?0.:clamp(res[i]*mg,-1.e8,1.e8);
   b[i]=i==N?0.:clamp(bid[i]*mg,-1.e8,1.e8);
  }
  for(int i=0;i<=N;i++)for(int j=0;j<=N;j++){
   unsigned e=junction[i][j];
   double value=(e&524287)*slope-.000002*(e>>19);
   if(on)value+=relief.rebate[i][j];
   int32_t q=int32_t(value*mg-a[i]-b[j]);
   terms[i*width+j]=T(e)+(T(uint32_t(q))<<32);
  }
 }
 void refresh(const State&s){
  if(flip!=mirrored||on!=(relief.strength>0.)||fabs(.001*s.invQG-slope)>slope*(policy&4?.036:.006))build(s);
  slack=7*unit+300000.*fabs(.001*s.invQG-slope);
 }
} grain;
