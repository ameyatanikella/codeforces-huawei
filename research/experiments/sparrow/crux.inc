// Budget extra branches at the decision where competing continuations
// are close. The hard node cap applies to a whole chain, including
// retries in descendants. Loss of the first choice never changes the
// allowance or the original random draw on another path.
struct Crux{
 int mode=0,left=0,n=0,lim=0,budget=0,fork=0;
 double phase=0,margin=0;
 ll roots=0,used=0,done=0,expanded=0,finished=0,deep=0;
 bool learned=false;
 void init(){
  mode=atoi(envs("MODE","0"));
  learned=mode&512;
  margin=mode&16?.07:mode&32?.32:mode&64?1e5:.16;
  lim=mode&128?7:mode&256?26:16;
 }
 void begin(double room){
  roots++;n=fork=0;left=mode&1?0:mode&2?1:mode&4?4:mode&8?10:2;
  if(mode&1024)left=phase<.36?0:phase<.65?1:4;
  if(mode&2048)left=phase<.36?4:1;
  if(mode&4096)left=room>-.3*scal?left:1;
  if(mode&8192)left=room>-.3*scal?0:left;
 }
 bool branch(int depth){
  if(!depth||!left||n>=lim)return false;
  if((mode&16384)&&depth<prevDepth-1)return false;
  if((mode&32768)&&depth==prevDepth)return false;
  if((mode&65536)&&depth<prevDepth-3)return false;
  return true;
 }
 bool tryMore(int depth,double key,double first,double val){
  if(!branch(depth)||first-key>margin*scal)return false;
  if((mode&131072)&&key<-.05*scal)return false;
  if((mode&262144)&&val<-.48*scal)return false;
  if((mode&524288)&&depth<prevDepth-max(0,left-1))return false;
  --left;++expanded;++fork;
  return true;
 }
 double worth(const Move&m,double x,double y,double z,double d,double price,double p,bool old){
  double hi=max({x,y,z}),lo=min({x,y,z}),mid=x+y+z-hi-lo;
  double c=.35*hi-.068*mid+.097*lo-.21*min(0.,d+hi);
  double r=.051*old-.059*min(1.,.01*(m.c+1-m.a))-.024*(m.a+1==m.b||m.b==m.c);
  r+=.055*clamp(m.dC*price*INV_B/scal,-1.,1.)+.121*clamp(p/scal,-1.,1.);
  c+=scal*(r+(mode&1048576?.05:mode&2097152?.30:.17));
  if(mode&4194304)c+=.35*(.86*hi-c);
  return c;
 }
 void show(ll it,ll ok){
  fprintf(stderr,"crux %lld %lld %lld %lld %lld %lld %lld %lld\n",it,ok,roots,used,done,expanded,finished,deep);
 }
} crux;
