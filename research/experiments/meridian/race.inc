// Fork after a common burn-in. Alternate the two routes long enough for
// their successor sets to diverge. The routes have separate temperature
// controllers and window prices, and share learned proposals and repairs.
struct Relay{
 struct Copy{
  State s;
  WindowPenalty w;
  Drift drift;
  Flow flow;
  int hist[505]{};
  double adj=0,ema=-1,control=1;
 } wait;
 bool live=false;
 int mode=0,chunk=0,blocks=0,age=0,slot=0;
 double start=0,stop=0,moveAt=0,weight=0;
 double score[2]{},high[2]{};
 RNG dice{377389121};
 void init(int m){
  mode=m;
  chunk=m&1?8192:m&2?131072:32768;
  blocks=m&4?2:m&8?16:6;
  start=m&16?.19:m&32?.635:.38;
  stop=m&64?.73:.936;
 }
 inline double quality(const State&s,const WindowPenalty&w,double price,double pressure){
  return logq(s.G)-.002*s.E-s.cost*price*INV_B-w.total*pressure;
 }
 void observe(const State&s,const WindowPenalty&w,double price,double pressure){
  double a=quality(s,w,price,pressure);
  score[slot]+=.079*(a-score[slot]);
  high[slot]=max(high[slot],a);
 }
 void shift(State&s,WindowPenalty&w,int*hist,double&adj,double&ema,double&control){
  swap(s,wait.s);swap(w,wait.w);
  for(int u=0;u<N;u++)swap(hist[u],wait.hist[u]);
  swap(ema,wait.ema);swap(adj,wait.adj);swap(control,wait.control);
  swap(flow,wait.flow);swap(drift,wait.drift);
  slot^=1;
 }
 void tick(State&s,WindowPenalty&w,int*hist,double&adj,double&ema,double&control,
           double frac,long step,double price,double pressure,double T,bool ending){
  if(live)observe(s,w,price,pressure);
  if(!ending&&(step&(chunk-1)))return;
  if(!live){
   if(ending||frac<start||frac>=stop||frac<moveAt)return;
   wait.s=s;wait.w=w;wait.drift=drift;wait.flow=flow;
   copy_n(hist,N,wait.hist);wait.adj=adj;wait.ema=ema;wait.control=control;
   slot=age=0;live=true;
   score[0]=score[1]=high[0]=high[1]=quality(s,w,price,pressure);
   if(mode&128)wait.adj+=.14,adj-=.06;
   return;
  }
  if(++age<blocks&&!ending&&frac<stop){
   shift(s,w,hist,adj,ema,control);
   return;
  }
  double now=quality(s,w,price,pressure),then=quality(wait.s,wait.w,price,pressure);
  double d=then-now;
  if(mode&256)d=.35*d+.65*(score[1-slot]-score[slot]);
  if(mode&512)d=.57*d+.43*(high[1-slot]-high[slot]);
  if(mode&1024)d+=log(max(1.e-9,dice.uni())/max(1.e-9,dice.uni()))*T;
  if(d>0)shift(s,w,hist,adj,ema,control);
  live=false;moveAt=frac+(mode&2048?.068:mode&4096?.0:.023);
  if(!w.total)offerBest(s);
 }
} relay0;
