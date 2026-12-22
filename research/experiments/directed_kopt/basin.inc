// A second acceptance decision applies to a complete walk between two
// checkpoints. The inner walk crosses barriers at its own temperature.
// Both endpoints are valued using the same window pressure and prices.
// Any legal optimum encountered in between remains eligible for BEST.
struct Basin{
 int plan=0;
 bool live=false,dir=false;
 State anchor;
 WindowPenalty windows;
 double rate=0,price=0,press=0;
 long entry;
 long trials=0,admitted=0,profitable=0,held=0,accepted=0,restored=0,checked=0;
 int span()const{return plan&1?256:plan&2?4096:plan&4?8192:1024;}
 void verify(const State&s,const WindowPenalty&w){
  if(!(plan&65536))return;
  ++checked;
  ll g,e;fullGEi(s.p,g,e);
  if(s.cost>B||fullCost(s.p)!=s.cost||g!=s.Gi||e!=s.Ei)abort();
  int d=0;
  for(int i=0;i<N;i++){
   int v=s.p[i];
   if(s.pos[v]!=i||w.distance(v,i)>8)abort();
   for(int p:pred[v])if(s.pos[p]>=i)abort();
   d+=w.multiplier[v]*w.distance(v,i);
   if(w.total&&w.prefix[i+1]!=d)abort();
  }
  if(w.total!=d)abort();
 }
 void begin(const State&s,const WindowPenalty&w,long count,double f,double invT,double c,double pressure){
  if(live||f<(plan&128?.48:plan&256?.03:.19)||f>(plan&512?.68:.94))return;
  live=true;dir=mirrored;
  anchor=s;windows=w;entry=count;
  rate=invT;price=c;press=pressure;
 }
 double factor()const{return plan&8?1.08:plan&16?1.4:plan&32?1.66:plan&64?1.:1.22;}
 void close(State&s,WindowPenalty&w,RNG&r,long&count){
  if(!live)return;
  live=false;
  if(plan&65536){
   if(dir!=mirrored)abort();
   verify(s,w);
  }
  if(s.Gi==anchor.Gi&&s.Ei==anchor.Ei&&s.cost==anchor.cost&&s.p==anchor.p)return;
  ++trials;
  double delta=s.F()-anchor.F()-(price-1)*(s.cost-anchor.cost)*INV_B-(w.total-windows.total)*press;
  if(relief.strength&&!(plan&1024)){
   double d=0;
   auto&v=relief.rebate;
   for(int i=1;i<N;i++)d+=v[s.p[i-1]][s.p[i]]-v[anchor.p[i-1]][anchor.p[i]];
   delta+=(plan&2048?.4:1.)*d;
  }
  long n=max(1L,count-entry);
  double room=coins[r.next()&4095]*(plan&4096?.48:plan&8192?2.4:plan&16384?.08:1.12);
  if(plan&32768)room*=sqrt(min(40.,.5+n*.5));
  held+=n;
  if(delta*rate+room>=0){
   ++admitted;accepted+=n;profitable+=delta>=0;
   return;
  }
  s=anchor;w=windows;
  if(!(plan&131072))count=entry;
  ++restored;
  tide.record(s);
  verify(s,w);
 }
} basin;
