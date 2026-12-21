// Two temperatures share the observations of good links, but maintain
// separate tours and separate histories of how far each tour has moved.
struct Replicas{
 State spare;
 Flow spareFlow;
 Drift lag;
 int other[505]={};
 int mode=0,passes=0,hops=0,exchanges=0,copies=0,t=0,period=5,span=2;
 double start=.44,stop=.976,ratio=.80,tolerance=9.,upto=0.;
 bool second=false,ready=false;
 void flip(){
  if(!ready)return;
  reverse(spare.p.begin(),spare.p.end());spare.rebuild(0,N-1);
  lag=Drift{};spareFlow=Flow{};
  for(int i=0;i<N;i++)other[spare.p[i]]=spare.at(i+1);
 }
 double energy(const State&s,const WindowPenalty&w,double price,double pressure){
  double x=s.F()-(price-1.)*s.cost*INV_B;
  if(!w.freeAll)for(int k=0;k<N;k++){
   int v=s.p[k];x-=pressure*w.multiplier[v]*w.distance(v,k);
  }
  return x;
 }
 void swapRoute(State&s,WindowPenalty&w,int *hist){
  swap(spare,s);swap_ranges(other,other+N,hist);
  swap(lag,drift);swap(spareFlow,flow);
  w.init(s);
  for(int i=0;i<N;i++)w.prefix[i+1]=w.prefix[i]+w.D[i];
  w.total=w.prefix[N];
  hops++;
 }
 void manage(State&s,WindowPenalty&w,int *hist,RNG&r,double f,double price,double pressure,double inv){
  if(!mode||f<start)return;
  if(!ready){
   ready=true;spare=s;
   lag=drift;spareFlow=flow;
   copy_n(hist,N,other);
  }
  if(f>=stop){
   if(t<0)return;
   t=-1;
   if(energy(s,w,price,pressure)<energy(spare,w,price,pressure))swapRoute(s,w,hist);
   second=false;return;
  }
  bool use=(t++%period)<span;
  if(use==second)return;
  passes++;
  double d=(energy(s,w,price,pressure)-energy(spare,w,price,pressure))*inv;
  bool change=true;
  if(mode&1){
   // Exchange thermal labels with a probability depending on the
   // energy difference of the replicas at the same current prices.
   double v=(second?-1.:1.)*(1./ratio-1.)*d;
   if(v>0.||-v<coins[r.next()&4095])change=false,exchanges++;
  }
  if((mode&2)&&abs(d)>tolerance){
   if(d<0)swapRoute(s,w,hist);
   spare=s;lag=drift;spareFlow=flow;
   copy_n(hist,N,other);copies++;change=false;
  }
  if(change)swapRoute(s,w,hist);
  second=use;
 }
} replicas;
