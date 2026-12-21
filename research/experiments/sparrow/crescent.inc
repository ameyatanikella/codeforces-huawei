// After the first acceptable closure, compare remaining cuts at this
// depth. A further recursive probe must beat the winning closure. Keep
// its move and the exact penalty for rollback if the probe fails.
struct Crescent{
 int mode=0,wait=0,cap=0,room=0,keep=0;
 long long passed=0,live=0,offers=0,higher=0,probes=0,took=0,checked=0;
 double gain=0,f=0,threshold=0,extra=0;
 bool active=false;
 void init(){mode=atoi(envs("MODE","0"));}
 void step(double phase){
  f=phase;
  active=f>=(mode&1?.29:mode&2?.65:0.)&&f<(mode&4?.49:mode&8?.79:1.);
  if((mode&16)&&!chronicle.active)active=false;
  if((mode&32)&&chronicle.active)active=false;
  wait=mode&64?3:mode&128?9:mode&256?18:999;
  cap=mode&512?2:mode&1024?4:999;
  room=mode&2048?1:mode&4096?3:mode&8192?20:0;
  threshold=(mode&16384?.008:mode&32768?.075:mode&65536?.21:2.)*scal;
  extra=(mode&131072?.01:mode&262144?.055:0.)*scal;
 }
 bool willing(int depth)const{
  if((mode&524288)&&depth==prevDepth)return false;
  if((mode&1048576)&&depth!=prevDepth)return false;
  return active&&!(mode&2097152);
 }
 void show(long it,long ac){
  fprintf(stderr,"crescent %ld %ld %lld %lld %lld %lld %lld %lld %lld %.4f\n",it,ac,passed,live,offers,higher,probes,took,checked,gain);
 }
} crescent;
