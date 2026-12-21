// Complete a selected prefix by placing every unchosen piece in
// reference order. It is still topological. Each remaining run only
// shifts to the right, so one interval minimum certifies its windows.
// Inversions between the chosen and unchosen pieces have already been
// billed. Only connector terms remain for the linearized score.
 int settings=0,stopG=0,thin=0;
 int slack[M][M];
 double weigh=0,clip=0;
 ll proposed=0,legal=0,highs=0,moves=0,paid=0,certified=0;
 ll sweeps=0,above=0;
 double improvement=0,sum=0;
 void startG(){
  settings=atoi(envs("MODE","0"));
  stopG=settings&1?2:settings&2?3:6;
  thin=settings&4?1:settings&8?3:settings&16?7:0;
  weigh=settings&32?.08:settings&64?.21:settings&128?.49:settings&256?-.16:0.;
  clip=settings&512?1.6:settings&1024?.23:.64;
  if(settings&2048)fee=.096;
  if(settings&4096)fee=.31;
  if(settings&8192)width=125;
  if(settings&16384)width=466;
  if(settings&32768)degree=8;
  if(settings&65536)degree=22;
  if(settings&131072)span=65;
  if(settings&262144)span=144;
  if(settings&524288)noise=.011;
  if(settings&1048576)noise=.109;
 }
 void prepG(){
  ++sweeps;
  for(int i=0;i<units;i++){
   int z=N;
   for(int j=i;j<units;j++)slack[i][j]=z=min(z,job[j].late-pi[j]);
  }
 }
 double finishG(int start,Mask mask,int time,bool&ok){
  Mask open={mask.a&~(mask.a<<1),mask.b&~((mask.b<<1)|(mask.a>>63))};
  Mask close={mask.a&~((mask.a>>1)|(mask.b<<63)),mask.b&~(mask.b>>1)};
  double z=0;int v=start;
  ++proposed;ok=true;
  while(open){
   int i=open.pop(),j=close.pop();
   if(time-pi[i]>slack[i][j])ok=false;
   z+=value[v][i];time+=pi[j+1]-pi[i];v=j;
  }
  legal+=ok;
  return z+value[v][units];
 }
 void checkG(const State&s,bool rev,int l,int r,int m,int k,const Mask&left,int ix,int i,double d){
  int row[M];row[k]=i;int n=k+1,id=ix;
  for(int t=k-1;t>=0;t--){auto e=route[t][id];id=e.father;row[t]=e.job;}
  Mask a=left;while(a)row[n++]=a.pop();
  if(n!=m)abort();
  auto p=s.p;int q=l;
  for(int x=0;x<n;x++){
   auto&z=job[row[rev?n-1-x:x]];
   for(int j=z.at;j<z.to;j++)p[q++]=s.p[j];
  }
  if(!validOrder(p)||q!=r)abort();
  ll g,e;fullGEi(p,g,e);
  double delta=(g-s.Gi)*slope-(e-s.Ei)*.000002-(fullCost(p)-s.cost)*costPrice*INV_B;
  if(abs(delta-d*unit)>1.e-8)abort();
  ++certified;
 }
 void showG(){
  fprintf(stderr,"glen %lld %lld %lld %lld %lld %lld %lld %lld %.9f %.9f\n",sweeps,proposed,legal,highs,moves,paid,certified,above,improvement,sum);
 }
