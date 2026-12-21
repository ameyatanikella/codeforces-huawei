// Schedule recently disturbed vertices for additional proposals. The
// queue is updated only on a completed change. A random delay separates
// a successful rotation from the next visit to its endpoints.
// See https://arxiv.org/abs/1705.01076 on active nodes in SOP local search.
struct Spark{
 int mode=0,depth=0,rate=0,skip=0;
 int picked[4096],end=0;
 int queued[505],list[505],cnt=0;
 ll ask=0,prefer=0,good=0,wins=0;
 bool used=false;
 void init(){
  mode=atoi(envs("MODE","0"));
  depth=mode&1?20:mode&2?384:89;
  rate=mode&4?2:mode&8?10:5;
  skip=mode&16?17:mode&32?110:0;
 }
 void phase(double f){
  if(mode&64)rate=f<.4?0:6;
  if(mode&128)rate=f<.56?7:0;
  if(mode&256)rate=1+int(f*10.);
 }
 inline void append(int u){
  if(u<0)return;
  picked[end++&4095]=u;
  if((mode&512)&&!queued[u])list[cnt++]=u,queued[u]=1;
 }
 void wake(const State&s,int a,int b,int c){
  for(int k:{a,b,c}){
   if(!(mode&1024))append(s.at(k-1));
   if(!(mode&2048))append(s.at(k));
   if(mode&4096)append(s.at(k-2)),append(s.at(k+1));
   if((mode&8192)&&k>0){
    int x=s.p[k-1];
    if(!succ[x].empty())append(succ[x][end%succ[x].size()]);
    if(!pred[x].empty())append(pred[x][end%pred[x].size()]);
   }
  }
 }
 void changed(const State&s,const Move&m){
  if(!m.type)wake(s,m.a,m.a+m.c+1-m.b,m.c+1);
  else wake(s,m.a,m.b,m.c+1);
  if(used)++wins;
 }
 int choose(const State&s,int u,uint64_t bits,bool fan){
  used=false;ask++;
  if(int((bits>>12)&15)>=rate||(mode&16384&&fan)||(mode&32768&&!fan))return u;
  int x;
  if(mode&512){
   if(!cnt)return u;
   x=list[--cnt];queued[x]=0;
  }else{
   if(end<=skip)return u;
   int lag=((bits>>23&65535)*min(depth,end-skip))>>16;
   x=picked[(end-1-lag-skip)&4095];
  }
  if(mode&65536){
   int v=s.at(s.pos[x]-1);
   if(v>=0)x=v;
  }
  if((mode&131072)&&trust[x]>=13)return u;
  used=true;prefer++;return x;
 }
 void show(){fprintf(stderr,"spark %lld %lld %lld %d %d\n",ask,prefer,wins,end,cnt);}
} spark;
