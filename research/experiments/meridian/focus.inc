// Interleave ordinary global search with short temperature cycles.
// Pick a neighborhood of the route for requests. The continuation search
// can still reach any agent, so boundaries can move between neighborhoods.
// Retain the peak during a cycle using a fixed evaluation price.
struct CycleSearch{
 int mode=0,length=0,radius=0,begin=0;
 bool running=false,local=false;
 long seen=0;
 State peak;
 double rate=0,charge=0,top=0,allowance=0;
 void init(int m){
  mode=m;length=m&1?4096:m&1024?512:2048;
  radius=min(N,m&128?max(24,N/3):max(20,N/7));
 }
 int pick(const State&s,int u,uint64_t r)const{
  if(!local||((r>>52)&7)==0)return u;
  return s.p[begin+((uint32_t(r>>8)&65535)*radius>>16)];
 }
 double mark(const State&s,const WindowPenalty&w)const{
  return logq(s.G)-s.cost*rate-.002*s.E-charge*w.total;
 }
 void check(const State&s,const WindowPenalty&w,long accepted){
  if(!running||accepted==seen)return;
  seen=accepted;
  double f=mark(s,w);
  if(f>top)peak=s,top=f;
 }
 void seal(State&s,WindowPenalty&w){
  if(!running)return;
  running=local=false;
  if((mode&32)||top<=mark(s,w)+allowance)return;
  s=peak;
  if(!w.freeAll){
   w.init(s);
   for(int i=0;i<N;i++)w.prefix[i+1]=w.prefix[i]+w.D[i];
   w.total=w.prefix[N];
  }
  if(!w.total)offerBest(s);
 }
 void start(const State&s,const WindowPenalty&w,long n,long t,RNG&r,double invT,double price,double pressure,double frac){
  if(frac<(mode&2?.29:.62)||frac>=.958||(!(mode&4)&&!(t&length)))return;
  local=!(mode&8);running=true;
  int center=r.range(N);
  if(BADN&&r.range(4)<3)center=s.pos[BADA[r.range(BADN)]];
  if(mode&256)center=r.range(N);
  begin=clamp(center-radius/2,0,N-radius);
  rate=price*INV_B;
  charge=pressure;
  seen=n;peak=s;
  top=mark(s,w);
  allowance=(mode&64)?0.:-log(1.-r.uni())*2.4/invT;
 }
 double heat(long t){
  if(!running||(mode&16))return 1.;
  double u=double((t&(length-1))+128)/length;
  return (mode&512)?1.19-.56*u:1.46-.91*u;
 }
} cycle0;
