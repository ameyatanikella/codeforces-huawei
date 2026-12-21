// Online estimates of how much can be recovered at an open join. Work
// in units of the local gain scale, and learn the error of the dual-price
// estimate. The return uses the actual score of a completed repair.
struct Cairn{
 struct Entry{float avg;int when;};
 Entry link[505][505],out[505],in[505];
 int mode=0,life=0;double rate=0,blend=0,combine=0,last=0,discount=0;
 long long updates=0,success=0,calls=0,hits=0;
 double mae=0,raw=0,mean=0;
 void init(){
  mode=atoi(envs("MODE","0"));
  life=mode&1?140:mode&2?32000:2300;
  rate=mode&4?.11:mode&8?.78:.36;
  blend=mode&16?.28:mode&32?1.3:.72;
  combine=mode&64?0.:mode&128?1.:.31;
  discount=mode&256?.7:mode&512?1.:.91;
 }
 double read0(const Entry&e)const{
  return tide.at-e.when>life?0.:e.avg;
 }
 double read(int x,int y)const{
  if(mirrored)swap(x,y);
  double p=read0(link[x][y]);
  if(combine)p+=combine*(.5*(read0(out[x])+read0(in[y]))-p);
  return p;
 }
 void put(Entry&e,double delta,double step){
  double p=read0(e);e={float(p+step*(delta-p)),tide.at};
 }
 void learn(int x,int y,double loss,double room,double rawPeak,double optPeak,int depth,bool won){
  if(x<0||y<0)return;
  if((mode&1024)&&depth<prevDepth)return;
  ++updates;success+=won;
  double close=won?last:min(0.,rawPeak);
  if(!won&&!(mode&2048))close=max(close,min(0.,optPeak-(mode&4096?.18:.07)*scal));
  double delta=(close-room-loss)/scal;
  if(mode&8192){
   double surprise=clamp((room+loss)/scal,-.5,.5);
   delta=(won?.18:-.12)-.23*surprise;
  }
  if(mode&16384)delta=won?.15:-.1;
  double a=clamp(delta,-.45,.45);
  raw+=abs(a);mae+=abs(a-read(x,y));mean+=a;
  if(mirrored)swap(x,y);
  put(link[x][y],a,rate);
  if(combine)put(out[x],a,rate*.46),put(in[y],a,rate*.46);
 }
 double adjust(double loss,int x,int y,int depth){
  if((mode&32768)&&depth==prevDepth)return loss;
  if((mode&65536)&&depth<prevDepth)return loss;
  ++calls;double u=read(x,y);hits+=u!=0.;
  return loss+blend*scal*u;
 }
 void show(){
  double z=max(1LL,updates);
  fprintf(stderr,"cairn %lld %lld %lld %lld %.5f %.5f %.5f\n",updates,success,calls,hits,raw/z,mae/z,mean/z);
 }
} cairn;
