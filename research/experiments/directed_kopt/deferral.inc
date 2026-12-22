// Carry a bounded number of reversed precedence arcs through an exchange.
// A rotation flips exactly the pairs straddling its two blocks. Count each
// such arc once by scanning the shorter block. Internal paths may be illegal.
// The incumbent, the hard search and the printed answer must be feasible.
struct Deferral{
 int plan=0,live=0,cap=0,peak=0;
 long long calls=0,entered=0,fixed=0,active=0,checks=0;
 double rate=0.,unit=0.;
 bool soft=false;
 void setup(int mode,int arcs,double scale){
  plan=arcs?mode:0;unit=scale;
 }
 int full(const State&s)const{
  int n=0;for(int u=0;u<N;u++)for(int v:succ[u])n+=s.pos[u]>s.pos[v];
  return n;
 }
 void audit(const State&s){
  if(plan&65536){
   ++checks;if(live!=full(s)||live<0)abort();
  }
 }
 void update(double frac,double invT){
  soft=plan&&frac>=(plan&32?.24:.02)&&frac<(plan&64?.58:plan&128?.94:.78);
  cap=soft?(plan&4?1:plan&8?8:3):0;
  rate=soft?((plan&1?.9:plan&2?3.2:1.65)/invT+(plan&16?.036:.11)*unit):unit;
  if(soft&&(plan&256))rate*=.45+1.8*frac;
  if(soft&&(plan&512))rate=(plan&1?.08:plan&2?.35:.17)*unit;
 }
 int change(const State&s,const Move&m){
  if(!soft&&!live)return precedenceBlock(s,m)?0:10000;
  ++calls;
  int a=m.a,b=m.b,c=m.c;
  int n=0;
  if(b-a<=c+1-b){
   for(int k=a;k<b;k++){
    int u=s.p[k];for(int v:succ[u])n+=unsigned(s.pos[v]-b)<=unsigned(c-b);
    if(live)for(int v:pred[u])n-=unsigned(s.pos[v]-b)<=unsigned(c-b);
   }
  }else{
   for(int k=b;k<=c;k++){
    int v=s.p[k];for(int u:pred[v])n+=unsigned(s.pos[u]-a)<unsigned(b-a);
    if(live)for(int u:succ[v])n-=unsigned(s.pos[u]-a)<unsigned(b-a);
   }
  }
  return live+n<=max(live,cap)?n:10000;
 }
 void record(int n){
  if(n>0)++entered;if(n<0)++fixed;
  live+=n;peak=max(peak,live);
 }
} debt;
