// Retain states from one short part of the trajectory. At the end of
// that interval sample whether to keep the endpoint or branch from an
// earlier state. Re-evaluate all dynamic prices in one consistent frame.
// The route history survives a branch. Discard checkpoints on inversion.
struct Riprap{
 CONF
 State q[32];
 int used=0,repeat=0;
 RNG rr{5291107};
 double variation=0;
 DIAG
 double score(const State&s,const WindowPenalty&w,double price,double pressure)const{
  double f=s.F();
  if(!(mode&32))f-=(price-1.)*s.cost*INV_B;
  int bill=0;
  if(!w.freeAll)for(int k=0;k<N;k++){
   int u=s.p[k];bill+=w.multiplier[u]*w.distance(u,k);
  }
  f-=pressure*bill;
  if(relief.strength&&!(mode&16)){
   double z=0;
   for(int k=1;k<N;k++)z+=relief.rebate[s.p[k-1]][s.p[k]];
   f+=z*((mode&64)?.45:1.);
  }
  return f;
 }
 bool exchange(State&s,WindowPenalty&w,double price,double pressure,double invT,double f,int *hist){
  if(!mode||f<((mode&256)?.53:.12)||f>((mode&512)?.74:.978))return false;
  int h=mode&4?2:mode&8?32:8;
  if(used<h){
   if(!used||(mode&1))q[used]=s;
   ++used;return false;
  }
  EPOCH
  double v=score(s,w,price,pressure);
  double t=(mode&2)?.54:(mode&128)?.09:.235;
  double z=sqrt(double(N))/invT;
  int pick=-1;
  double peak=v;
  double start=score(q[0],w,price,pressure);
  variation+=.21*(min(2.,abs(v-start)/z)-variation);
  if(mode&2048)t*=clamp(variation/.28,.35,2.);
  int left=repeat>=2&&!(mode&4096);
  int end=(mode&1)?used:1;
  for(int j=left;j<end;j++){
   double key=j?score(q[j],w,price,pressure):start;
   if(key>peak)peak=key,pick=j;
  }
  double loss=(peak-v)/z;
  bool take=pick>=0&&loss>t*coins[rr.next()&4095];
  if(take){
   NOTE
   repeat=pick?0:repeat+1;
   s=q[pick];
   w.init(s);w.prefix[0]=0;
   for(int i=0;i<N;i++){
    int u=s.p[i];w.prefix[i+1]=w.prefix[i]+w.D[i];
    if(!(mode&1024)){
     hist[u]=s.at(i+1);flow.prev[u]=i+1<N?s.p[i+1]:N;flow.place[u]=i;
    }
   }
   w.total=w.prefix[N];
   tide.record(s);
   CHECK
  }else repeat=0;
  used=1;q[0]=s;
  return take;
 }
} riprap;
