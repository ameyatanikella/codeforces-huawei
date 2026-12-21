// Retain a sample of unfinished legal topological orders on the way
// back up a failed chain. Their bad join may disappear when the prefix
// of one proposal is paired with the suffix of another.
struct Shoal{
 int mode=0,period=0;
 int16_t p[505];
 double key=-1e30,phase=0,until=.18,credit=0;
 ll checks=0,stored=0,replaced=0,copied=0;
 RNG pick{769425139037ULL};
 void init(){
  mode=atoi(envs("MODE","0"));period=mode&1?4:mode&2?1:2;
  until=mode&4?.58:mode&8?.78:.23;
  credit=mode&16?.95:mode&32?.0:.48;
 }
 void put(const State&s,WindowPenalty&w,double room,double pressure,double low,int depth){
  if(phase<until||phase>=.98)return;
  if((mode&64)&&depth==prevDepth)return;
  if((mode&128)&&depth!=prevDepth)return;
  if((mode&256)&&w.total>0)return;
  if((mode&512)&&((pick.next()&7)!=0))return;
  ++checks;
  double value=room-credit*low;
  if(mode&1024)value=s.F()-w.total*pressure-credit*low;
  if(mode&2048)value=-w.total*pressure-credit*low;
  if(mode&4096)value+=.13*scal*shock[pick.next()&65535];
  if(mode&8192)value+=(prevDepth-depth)*.036*scal;
  if(value>key){
   key=value;++stored;
   copy_n(s.p.data(),N,p);
  }
 }
 void flip(){if(key>-1e29)reverse(p,p+N);}
 bool save(int16_t*dst,int index){
  if(index%period||key<=-1e29)return false;
  copy_n(p,N,dst);++replaced;key=-1e30;
  return true;
 }
 void show(){fprintf(stderr,"shoal %lld %lld %lld %lld\n",checks,stored,replaced,copied);}
} shoal;
