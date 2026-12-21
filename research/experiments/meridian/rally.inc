// Keep the best route from a variable number of successful moves.
// A hot phase first explores alternative exchanges and a cold phase
// follows up. If the search stopped improving, try a hotter excursion
// from the saved route. Recompute all window totals on a restoration.
struct Rally{
 State leader;
 int mode=0,age=0,limit=0,quiet=0;
 long moved=0,guard=0;
 double h=0,loss=0,fee=0,bill=0,high=0;
 bool racing=false;
 double quality(const State&s,const WindowPenalty&w){
  return logq(s.G)-.002*s.E-s.cost*bill-w.total*fee;
 }
 void init(int m){mode=m;limit=m&1?22:m&2?92:46;}
 void retain(const State&s,const WindowPenalty&w){
  high=quality(s,w);
  leader=s;
 }
 void apply(State&s,WindowPenalty&w,RNG&r,bool last){
  if(!racing)return;
  double cost=high-quality(s,w);
  if(cost>loss*(-log(1.-r.uni()))){
   s=leader;
   if(!w.freeAll){
    w.init(s);for(int j=0;j<N;j++)w.prefix[j+1]=w.prefix[j]+w.D[j];
    w.total=w.prefix[N];
   }
   if(!w.total)offerBest(s);
  }
  racing=false;
  quiet=last?0:quiet;
 }
 void inspect(const State&s,const WindowPenalty&w,long n){
  if(n==moved)return;
  age+=n-moved;moved=n;
  if(quality(s,w)>high)retain(s,w);
 }
 void update(State&s,WindowPenalty&w,RNG&r,long n,long t,double T,double price,double pressure,double frac){
  if(racing){
   if(age>=limit||t-guard>=8192){
    bool progress=high>h+(mode&64?0.:.7)*T;
    quiet=progress?0:min(10,quiet+1);
    apply(s,w,r,false);
   }else return;
  }
  if(frac<(mode&4?.38:.61)||frac>.959)return;
  if(!(mode&8)&&!(t&8192))return;
  guard=t;age=0;moved=n;
  fee=pressure;bill=INV_B*price;
  retain(s,w);h=high;
  loss=T*(mode&16?0.:mode&32?1.:2.4);
  racing=true;
 }
 double heat()const{
  if(!racing)return 1.;
  double q=double(age)/limit;
  double a=mode&128?0.:.045*quiet;
  return mode&256?(q<.5?1.33+a:.71):max(.48,1.49+a-(1.02+a)*q);
 }
} rally;
