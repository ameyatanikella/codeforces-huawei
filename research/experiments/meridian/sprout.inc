// Competing trajectories fork at an ordinary annealing state. Both branches
// continue training candidate and failure history, but use the same scoring
// price when competing to choose the next state of the main trajectory.
struct Branches{
 int mode=0,period=8192,forks=2,region=0,offset=0,step=0;
 long accepted=0;
 bool on=false;
 double baseline=0,pen=0,sample=0,rate=0;
 State root,choice;
 void init(int m){
  mode=m;
  forks=(mode&64)?4:2;
  period=m&1?4096:m&128?16384:8192;
  if(mode&32)region=min(N,max(29,N/4));
 }
 void localize(const State&s,RNG&r){
  if(!region)return;
  int c=r.range(N);
  if(BADN&&r.range(4))c=s.pos[BADA[r.range(BADN)]];
  offset=clamp(c-region/2,0,N-region);
 }
 int pick(const State&s,int u,uint64_t r){
  if(!on||!region||(r&7)==0)return u;
  return s.p[offset+((int(r>>15&65535)*region)>>16)];
 }
 double val(const State&s,const WindowPenalty&w,RNG&r)const{
  return logq(s.G)-s.cost*rate-.002*s.E-w.total*pen+(sample?sample*shock[r.next()&65535]:0.);
 }
 void observe(const State&s,const WindowPenalty&w,long n,RNG&r){
  if(n==accepted)return;
  accepted=n;
  double x=val(s,w,r);
  if(x>baseline)choice=s,baseline=x;
 }
 void load(State&s,WindowPenalty&w,const State&from){
  s=from;
  if(!w.freeAll){
   w.init(s);
   for(int i=0;i<N;i++)w.prefix[i+1]=w.prefix[i]+w.D[i];
   w.total=w.prefix[N];
  }
  if(!w.total)offerBest(s);
 }
 void finish(State&s,WindowPenalty&w){
  if(on){load(s,w,choice);on=false;}
 }
 void advance(State&s,WindowPenalty&w,long t,RNG&r){
  if(!on||t&(period/forks-1))return;
  if(!(t&(period-1)))finish(s,w);
  else{
   ++step;
   load(s,w,mode&8?choice:root);
   localize(s,r);
  }
 }
 void start(const State&s,const WindowPenalty&w,long n,long t,RNG&r,double invT,double price,double pressure,double frac){
  if(t&(period-1)||frac<(mode&2?.31:.595)||frac>.955||(!(mode&4)&&!(t&period)))return;
  step=0;on=true;
  localize(s,r);
  rate=INV_B*price;pen=pressure;
  sample=(mode&16?.0:mode&256?1.95:.81)/invT;
  accepted=n;
  choice=root=s;
  baseline=val(s,w,r);
 }
 double heat(long t)const{
  if(!on||mode&512)return 1.;
  int p=period/forks;
  double x=double((t&(p-1))+128)/p;
  return ((mode&1024)?(step&1?.86:1.22):1.)*(1.44-.91*x);
 }
} branches;
