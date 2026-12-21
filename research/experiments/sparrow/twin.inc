// Let a secondary route leave the basin while the main walk continues
// at its own temperature. The archive is shared, but displacement and
// cost estimates refer to just one route at a time.
struct Twin{
 int mode=0,step=32768,spacing=3,epoch=0,active=0,swaps=0,copies=0,phases=0;
 double start=.24,stop=.91,factor=1.,last=0.;
 struct Route{
  State s;
  Drift memory;
  int from[505];
  double mean=0,lag=0;
  int count=0;
 } other;
 bool ready=false;
 void init(){
  mode=atoi(envs("MODE","0"));ready=false;
  step=mode&1?8192:mode&2?131072:32768;
  spacing=mode&4?2:mode&8?5:3;
  start=mode&16?.08:mode&32?.51:.24;
  stop=mode&64?.69:mode&128?.97:.91;
  factor=mode&256?.84:mode&512?1.:mode&1024?1.37:1.13;
 }
 void flip(){
  if(!ready)return;
  auto&z=other.s;
  reverse(z.p.begin(),z.p.end());z.rebuild(0,N-1);
  for(int k=0;k<N;k++)other.from[z.p[k]]=z.at(k+1);
  other.memory.at=0;other.memory.ema=-1;
 }
 double eval(const State&s,double pressure,double price){
  int debt=0;
  for(int k=0;k<N;k++)debt+=WindowPenalty::distance(s.p[k],k);
  return s.F()-4.*debt*pressure-(price-1.)*s.cost*INV_B;
 }
 void windows(State&s,WindowPenalty&w){
  w.init(s);
  for(int k=0;k<N;k++)w.prefix[k+1]=w.prefix[k]+w.D[k];
  w.total=w.prefix[N];
 }
 void replace(State&s,int*h){
  other.s=s;other.memory=drift;copy_n(h,N,other.from);
 }
 void change(State&s,int*h){
  swap(s,other.s);swap(drift,other.memory);swap_ranges(h,h+N,other.from);
  ++swaps;
 }
 // Called at an adaptation boundary, after all metrics were charged
 // to the route that made those changes.
 bool advance(State&s,int*h,WindowPenalty&w,double f,double pressure,double price,long it,RNG&r,double temp){
  if(f<start||it==0||(it&(step-1))||(!ready&&f>=stop))return false;
  if(!ready){replace(s,h);ready=true;active=0;epoch=0;}
  if(epoch<0)return false;
  ++epoch;
  if(!active&&epoch%spacing&&f<stop)return false;
  double a=eval(s,pressure,price),b=eval(other.s,pressure,price);
  if(f>=stop){
   if(b>a)change(s,h);
   epoch=-1;active=0;
  }else if(active){
   ++phases;
   // Choose which of the two routes continues the long walk.
   double x=(a-b)/temp;
   double noise=mode&2048?0.:mode&4096?5.:1.2;
   bool win=x+noise*(shock[r.next()&65535]-shock[r.next()&65535])>0;
   if(mode&8192)win=x*(1.-1./factor)>-coins[r.next()&4095];
   if(!win)change(s,h);
   active=0;
   if((mode&16384)||(!(mode&32768)&&abs(x)>(mode&65536?1.:6.))){
    ++copies;replace(s,h);
   }
  }else{
   if(mode&131072)replace(s,h);
   change(s,h);active=1;
  }
  windows(s,w);return true;
 }
 void show(){fprintf(stderr,"twin %d %d %d\n",swaps,copies,phases);}
} twin;
