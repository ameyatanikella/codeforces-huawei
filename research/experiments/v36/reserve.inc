// A reserve follows the score of the single current route between refreshes.
// Recompute reference values whenever the prices or penalties can change.
// Condition whole moves, including fan proposals, on the same allowance.
struct Reserve{
 int style=atoi(envs("BANK","1")),period=atoi(envs("PERIOD","256"));
 double start=atof(envs("FROM",".35")),end=atof(envs("TO",".981"));
 double mix=atof(envs("PART",".86")),cap=atof(envs("CAPACITY","6"));
 double ratio=atof(envs("AMOUNT","1"));
 double pool=1,extra=0,keep=1,prior=0,last=0,average=0,tight=0,excess=0,inc=0;
 bool live=false;
 long previous=0,samples=0,jumps=0,changes=0,epochs=0;
 RNG clockR=RNG(119589158459ULL);
 double energy(const State&s,const WindowPenalty&w,double price,double pressure){
  return s.F()-(price-1.)*s.cost*INV_B-pressure*w.total;
 }
 void reset(bool soft,double t,const State&s,const WindowPenalty&w,double price,double pressure,long count){
  live=style&&soft&&t>=start&&t<end;
  if(live){
   prior=energy(s,w,price,pressure);
   previous=count;
  }else keep=1.,extra=0.;
 }
 void moved(const State&s,const WindowPenalty&w,double price,double pressure,double invT,long count){
  double at=energy(s,w,price,pressure);
  double step=(at-prior)*invT;
  double old=pool;
  if(style==1||style==4)pool=clamp(pool+ratio*step,0.,cap);
  if(style==5)pool=clamp(pool-ratio*step,0.,cap);
  if(style==6){
   last=.952*(last+step);
   pool=clamp(1.+last*ratio,0.,cap);
  }
  tight+=pool==0.;excess+=pool==cap;
  inc+=old==pool;
  ++changes;
  previous=count;prior=at;
  extra=mix*pool/invT;
 }
 void renew(double invT){
  ++epochs;
  if(style==3)pool=1.;
  else if(style!=6)pool=min(cap,coins[clockR.next()&4095]);
  keep=1.-mix;
  extra=mix*pool/invT;
 }
 double offer(double plain)const{
  double t=keep*plain+extra;
  return style==4?min(plain,t):t;
 }
} reserve0;
