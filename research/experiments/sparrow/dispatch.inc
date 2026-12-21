// Rank alternatives while the state, clock-dependent parameters, and
// window penalties remain unchanged. Do not transfer a random allowance
// from one rotation to another. An accepted move empties the buffer.
struct Dispatch{
 int mode=0,count=0,cap=0,delay=0,tuning=0;
 ll stamp=0,saved=0,rolled=0,replayed=0,tried=0,won=0,unused=0,promoted=0;
 double margin=0,rate=0,high=-1.e9,balance=0;
 Move record;
 void init(){
  mode=atoi(envs("MODE","0"));
  cap=mode&1?1:mode&2?3:mode&4?5:mode&8?9:2;
  margin=mode&16?0.:mode&32?.42:mode&64?1.38:mode&128?2.45:.91;
  delay=mode&256?16:mode&512?199:65;
  rate=mode&1024?.38:mode&2048?.76:.56;
  tuning=mode&4096?1:mode&8192?2:0;
 }
 void clear(){unused+=count;count=0;high=-1.e9;}
 bool add(const State&s,Move&m,double&room,double bump,double key,double peak,double middle,bool usual,double f,long ac,long it){
  if(count&&(stamp!=ac||it-saved>delay))clear();
  ++rolled;
  unsigned k=memo.mark(s,m);auto&c=memo.saved[k>>16];
  if(!(mode&16384)&&c.when&&c.key==k&&tide.at-c.when<4800&&room<=c.room)return false;
  if(!precedenceBlock(s,m))return false;
  if((mode&32768)&&usual)return true;
  if((mode&65536)&&f<.37)return usual;
  if((mode&131072)&&f>.7)return usual;
  if((mode&262144)&&!chronicle.active)return usual;
  if((mode&524288)&&chronicle.active)return usual;
  if(!count)stamp=ac,saved=it;
  int width=cap;
  if(mode&1048576)width=f<.33?1:f<.61?2:4;
  if(mode&2097152)width=f<.33?4:f<.61?2:1;
  double x=(room-bump)/scal;
  if(tuning==1)key=x+.76*peak-.18*middle;
  if(tuning==2)key=x;
  if(mode&4194304)key-=.035*min(40,m.c-m.a);
  if(mode&8388608)key+=.04*min(40,m.c-m.a);
  if(mode&16777216)key-=.84*peak;
  if(mode&33554432)key+=.97*peak;
  if(mode&67108864)key+=.81*clamp(m.dC*INV_B/scal,-1.,1.);
  if(mode&134217728)key-=.81*clamp(m.dC*INV_B/scal,-1.,1.);
  ++count;
  if(count>1&&key<=high){
   if(count<width&&!(usual&&(mode&268435456)))return false;
   m=record;room=balance;++replayed;
  }else if(count<width&&!(usual&&(mode&268435456))){
   record=m;balance=room;high=key;
   return false;
  }
  if(!usual)++promoted;
  count=0;high=-1.e9;
  if(mode&536870912){
   Move v=m;deltaBlock(s,v);
   if(v.dC!=m.dC||v.dGi!=m.dGi||v.dEi!=m.dEi||!precedenceBlock(s,v))abort();
  }
  ++tried;
  return true;
 }
 void show(long it,long ac){fprintf(stderr,"dispatch %ld %ld %lld %lld %lld %lld %lld %lld\n",it,ac,rolled,tried,replayed,won,unused,promoted);}
} dispatch;
