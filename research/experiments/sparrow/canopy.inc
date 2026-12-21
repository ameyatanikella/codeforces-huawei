// Replacing one entry in a collection of sixteen paths. A coverage
// objective is the sum, over directed links e, of H(count(e)). One
// route's removal decreases it by the sum of the discrete derivatives
// for just the links on that path. Compute all seventeen possible
// losses in a single pass over the same successor columns.
struct Canopy{
 struct Entry{double quality,cost,debt;int birth;};
 Entry member[17]{};
 int mode=0,age=0,n=0,kept=0,skipped=0,peakPenalty=0,verified=0;
 double variety=0,old=0,freq=0,spread=0,gap=0;
 double change[18]={},cum[18]={};
 void init(){
  mode=atoi(envs("MODE","0"));
  for(int i=1;i<=17;i++){
   double q=mode&1?double(i==1):mode&2?sqrt(double(i))-sqrt(double(i-1)):mode&4?1.-(i-1.)/16:1./i;
   if(mode&8)q=-q;
   change[i]=q;cum[i]=cum[i-1]+q;
  }
 }
 double charge(double pressure)const{
  return (mode&16)?pressure:(mode&32)?pressure*.32:0.;
 }
 double unit(const State&s)const{return .001+38*min(.01,s.invQG);}
 double grade(const Entry&a,double price,double pressure)const{
  return a.quality-(mode&64?(price-1.)*a.cost:0.)-charge(pressure)*a.debt;
 }
 double score(const State&s,int debt,double price,double pressure)const{
  return grade({s.F(),s.cost*INV_B,double(debt),0},price,pressure);
 }
 bool apply(const State&s,double f,double price,double pressure){
  Entry item{s.F(),s.cost*INV_B,double(peakPenalty),++age};
  if(recent.count<16){
   member[recent.slot]=item;
   return true;
  }
  n++;
  member[16]=item;
  double extra[17]={},val[17]={},pairs=0,full=0;
  int hist[506]={},c[17],fresh=0,distinct=0;
  for(int u=0;u<N;u++){
   for(int j=0;j<16;j++)c[j]=1+recent.next[u][j];
   c[16]=1+s.at(s.pos[u]+1);
   for(int h:c)if(h)++hist[h];
   for(int j=0;j<17;j++)if(c[j])extra[j]+=change[hist[c[j]]];
   if(c[16]&&hist[c[16]]==1)fresh++;
   for(int j=0;j<=16;j++){
    int h=c[j];
    if(!h||!hist[h])continue;
    if(mode&134217728)full+=cum[hist[h]];
    int k=hist[h]-int(c[16]==h);
    pairs+=k*(k-1)/2;distinct+=k!=0;
    hist[h]=0;
   }
  }
  if(mode&134217728){
   for(int victim=0;victim<17;victim++){
    double remain=0;
    for(int u=0;u<N;u++){
     for(int j=0;j<16;j++)c[j]=1+recent.next[u][j];
     c[16]=1+s.at(s.pos[u]+1);
     for(int j=0;j<17;j++)if(j!=victim&&c[j])remain+=change[++hist[c[j]]];
     for(int h:c)hist[h]=0;
    }
    if(abs(full-remain-extra[victim])>1.e-6)abort();verified++;
   }
  }
  double amplitude=mode&128?.009:mode&256?.077:mode&512?.19:mode&1024?0.:.031;
  if(mode&2048)amplitude*=.4+1.6*f;
  if(mode&4096)amplitude*=1.85-1.7*f;
  double expiry=mode&8192?.003:mode&16384?.09:mode&32768?0.:.024;
  double base=grade(item,price,pressure);
  int h=mode&65536?6:mode&131072?12:0;
  double worse=1.e90,meanAge=0;
  int slot=0;
  bool refresh=!(mode&262144);
  for(int j=0;j<=16;j++){
   double strength=(grade(member[j],price,pressure)-base)/unit(s);
   int a=age-member[j].birth;
   if(j!=16)meanAge+=a;
   val[j]=amplitude*extra[j]+((mode&524288)?0.:strength)-expiry*a;
   if(j==16&&refresh)continue;
   if(j<h)continue;
   if(val[j]<worse)slot=j,worse=val[j];
  }
  int stride=mode&2097152?4:2;
  if(mode&1048576)slot=recent.slot;
  else if(h&&age%stride)slot=(age-age/stride-1)%h;
  else if(h&&(mode&2097152)&&age%4==0&&slot==16)slot=h+age/4%(16-h);
  if((mode&4194304)&&!chronicle.active)slot=recent.slot;
  if((mode&8388608)&&f<.3)slot=recent.slot;
  variety+=double(distinct)/(N-1);old+=meanAge/16;freq+=pairs/(120.*(N-1));
  spread+=double(fresh)/(N-1);gap+=extra[slot];
  if(slot==16){skipped++;return false;}
  recent.slot=slot;member[slot]=item;++kept;
  return true;
 }
 void show(long it,long ac){
  double q=1./max(1,n);
  fprintf(stderr,"canopy %ld %ld %d %d %d %d %.6f %.6f %.6f %.6f %.6f\n",it,ac,n,kept,skipped,verified,variety*q,old*q,freq*q,spread*q,gap*q);
 }
} canopy;
