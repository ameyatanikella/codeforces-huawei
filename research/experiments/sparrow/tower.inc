// Learn the allowance required to repair a gap. Two rotations can
// produce the same opening while differing everywhere else. A failure
// here is a reason to skip searching, never to accept an unchecked path.
struct Tower{
 struct Mark{unsigned key;int stamp;float room;int count;};
 Mark marks[1<<16];
 int mode=0,age=0,first=0,base=0;
 double limit=0,more=0,phase=0;
 ll asks=0,seen=0,skip=0,fail=0,due=0,ex=0,ok=0,root=0;
 void init(){
  mode=atoi(envs("MODE","0"));first=tide.at;
  age=mode&1?12:mode&2?96:mode&4?2300:mode&8?20000:530;
  base=mode&16?1:mode&32?2:mode&64?3:0;
  limit=mode&128?-.075:mode&256?.049:mode&512?.155:0;
  more=mode&1024?.27:mode&2048?.87:mode&4096?1.5:0.;
 }
 unsigned key(const State&s,int g){
  int x=s.p[g-1],y=s.p[g];
  if(mirrored)swap(x,y);
  unsigned z=(x*509+y)*0x9e3779b9u;
  if(base){
   int h=s.at(g-2)+1,j=s.at(g+1)+1;
   if(mirrored)swap(h,j);
   z+=(base==2?0:h)*0x9137bc35u+(base==1?0:j)*0xa92d143du;
  }
  if(mode&8192)z+=(mirrored?N-g:g)/16*0xe77cd679u;
  return z;
 }
 Mark* find(const State&s,int g,double room,int depth,unsigned&k,bool&reject){
  if((mode&16384)&&depth==prevDepth)return nullptr;
  if((mode&32768)&&depth!=prevDepth)return nullptr;
  if((mode&65536)&&phase<.48)return nullptr;
  if((mode&131072)&&phase>.66)return nullptr;
  if((mode&262144)&&!chronicle.active)return nullptr;
  if((mode&524288)&&chronicle.active)return nullptr;
  ++asks;
  k=key(s,g);
  Mark&t=marks[k>>16];
  if(t.stamp>=first&&t.key==k&&tide.at-t.stamp<age){
   ++seen;
   if(t.count<=0)return &t;
   if(room<=t.room+limit*scal||mode&1048576){
    ++due;
    if((mode&2097152)&&t.count<2)return &t;
    if((mode&4194304)&&t.count<4)return &t;
    if((mode&8388608)&&reply.mem[s.p[g-1]][s.p[g]].way[0].when)return &t;
    if(!(mode&16777216)){
     reject=true;skip++;root+=depth==prevDepth;
     if(mode&33554432)t.stamp=tide.at;
    }else ex++;
   }
  }
  return &t;
 }
 void update(Mark*ptr,unsigned k,double room,double peak,bool won){
  if(!ptr)return;
  Mark&t=*ptr;
  if(won){
   ++ok;
   if(!(mode&67108864))t={k,tide.at,-1e8f,0};
   return;
  }
  ++fail;
  int cnt=0;
  double value=room+more*clamp(-peak,0.,.29*scal);
  if(t.key==k&&t.stamp>=first&&tide.at-t.stamp<age){
   cnt=t.count;
   if(mode&134217728)value=max(value,double(t.room));
  }
  t={k,tide.at,float(value),cnt+1};
 }
 void show(long it,long ac){fprintf(stderr,"tower %ld %ld %lld %lld %lld %lld %lld %lld %lld %lld\n",it,ac,asks,seen,skip,fail,due,ex,ok,root);}
} tower;
