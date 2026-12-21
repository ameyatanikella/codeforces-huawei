// Track how far this walk has moved from its own cheap arrangements.
// Charge for transient drift in the bill and release the multiplier
// before the final low-temperature phase.
struct Fiscal{
 int mode=0;
 double prior=0,floorCost=1,average=0,dev=0,extraRate=0;
 int ticks=0;
 void init(){mode=atoi(envs("MODE","0"));}
 double price(const State&s,double t,double scale,double base,double extra){
  if(t>.967)return 1.;
  double v=s.cost*INV_B;
  if(!ticks){prior=average=floorCost=v;dev=scale;extraRate=0;}
  ++ticks;
  double tau=mode&1?.02:mode&2?.28:.069;
  floorCost=min(v,floorCost+(v-floorCost)*tau*.17);
  average+=tau*(v-average);
  dev+=tau*(abs(v-average)-dev);
  double x=mode&4?(v-average)/(dev+scale):(v-floorCost-1.3*scale)/(5.*scale);
  if(mode&8)x=(v-floorCost-2*dev)/(dev+scale);
  if(mode&16)x=(average-floorCost)/(3.*scale);
  x=clamp(x,-1.,1.6);
  if(mode&32)x=-x;
  double k=mode&64?.12:mode&128?.62:.32;
  if(mode&256)x=0.;
  double wave=mode&512?5:mode&1024?22:11;
  if(mode&2048)x=sin(wave*t*6.2831853072);
  if(mode&4096)x=fmod(t*wave,1.)<.42?1.:-.54;
  if(mode&8192)x=1.;
  if(mode&16384)x=1.-t*1.85;
  if(mode&32768)x=clamp((t-.2)*6.,0.,1.);
  if(mode&65536)x*=.25+min(3.,extra);
  if(mode&131072)base=1.;
  if(mode&262144)base=1.+extra*.86*clamp((.64-t)*3.3,0.,1.);
  if(mode&524288)base=1.+extra*.58*clamp((.59-t)*7.,0.,1.);
  double amp=clamp(((mode&1048576?.68:mode&2097152?.96:.82)-t)*4.25,0.,1.);
  double y=clamp(base+amp*x*k,.56,3.7);
  prior=v;
  return y;
 }
} fiscal;
