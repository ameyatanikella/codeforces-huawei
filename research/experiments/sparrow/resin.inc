// At the start of a repair choose a continuation rule. Each action's
// yield uses all the work down the tree including any failed retry.
// Keep an exploration share and periodically discount stale samples.
struct Resin{
 int mode=0;
 long count[2]{},updated=0,checks=0,won[2]{};
 long long totalWork[2]{};
 void setup(){mode=atoi(envs("MODE","0"));}
 void show(long it,long ac){
  fprintf(stderr,"resin %d %ld %ld %ld %ld %ld %ld %ld %ld %lld %lld\n",mode,it,ac,count[0],count[1],updated,checks,won[0],won[1],totalWork[0],totalWork[1]);
 }
 struct Sample{double cost=0,hits=0;};
 struct Region{
  Sample v[2];
  int edge=128,epoch=0;
  void update(int i,int effort,double reward,int mode){
   Sample&t=v[i];t.cost+=effort;t.hits+=reward;
   if(++epoch%256==0){
    auto yield=[](Sample z){return (z.hits+8.)/(z.cost+18000.);};
    double x=yield(v[0]),y=yield(v[1]);
    int e=(int)clamp((mode&128?340.:730.)*(y-x)/(y+x),-97.,97.);
    edge=128+e;
    for(auto &h:v)h.cost*=.91,h.hits*=.91;
   }
  }
 } bank[4];
 RNG dice{154812679};
 int work=0;
 void visit(int len){work+=110+len;}
 int select(double raw,double q,double&lim,double&ext,double&mul,int&layer){
  int c=mode&8?int(raw<-.43*scal)+2*int(q<.23*scal):0;
  Region&r=bank[c];
  int p=mode&16?256-r.edge:mode&32?128:r.edge;
  int k=(dice.next()>>56)<(unsigned)p;
  if(mode&256)k=0;
  if(mode&512)k=1;
  work=238;
  if(!(mode&64))lim=k?.50:.235;
  if(mode&1)ext=k?2.22:1.18;
  if(mode&2)mul=k?.91:.75;
  if(mode&4)layer=k?15:6;
  count[k]++;
  return c+c+k;
 }
 void finish(int tag,bool ok,double df,double t){
  int k=tag&1;
  double value=ok;
  if(mode&1024)value*=clamp(1.+df/t*.52,.2,2.5);
  if(mode&2048)value*=clamp(1.+df/t*.17,.55,1.9);
  bank[tag>>1].update(k,work,value,mode);
  updated++;won[k]+=ok;totalWork[k]+=work;
  if(mode&4096){
   if(tag<0||tag>=8||!isfinite(value)||!(work>238)||bank[tag>>1].edge<31||bank[tag>>1].edge>225)abort();
   ++checks;
  }
 }
} resin;
