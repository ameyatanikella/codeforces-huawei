// The number of changed successor positions includes at most one event
// for each tail in a sample. Estimate a separate rate at each end from
// observed changes. Equal event rates give the original mobility target.
struct Hazel{
 int mode=0,first[2],rounds=0,checks=0;
 double step=0,weight=0,aim=0,forecast=0,rate[2][505],table[65];
 double expected[4][6]={};
 void init(const State&s){
  mode=atoi(envs("MODE","0"));
  first[0]=s.p.front();first[1]=s.p.back();
  step=mode&1?.036:mode&2?.245:.109;
  weight=mode&4?.46:mode&8?1.48:mode&16?-.72:1.;
  for(auto &a:rate)fill_n(a,N,.22);
  for(int i=0;i<=64;i++){
   double p=(i+.25)/64.5;
   table[i]=mode&32?p:mode&64?sqrt(-log(1.-p)):-log(1.-p);
  }
 }
 void observe(int u,int v,bool h){
  double&a=rate[mirrored][u];a+=step*(h-a);
  if(v>=0){
   double&b=rate[!mirrored][v];b+=step*(h-b);
  }
 }
 void start(const State&s){
  int head=s.p[0];
  double&b=rate[!mirrored][head];b+=step*((first[mirrored]!=head)-b);
  first[mirrored]=head;first[!mirrored]=s.p.back();
 }
 double update(double goal,double t,double f,int tau,int changed,int ac,int freeCount){
  ++rounds;
  double a=1.4*t*8192,b=t*8192*tau*.46;
  double long0=N*(1-exp(-b/N));
  double n[65]={},total=0,dom=0,conc=0;
  for(int u=0;u<N;u++){
   double v=rate[mirrored][u];
   if(mode&128)v=.5*v+.5*rate[!mirrored][u];
   int j=int(v*64.+.5);
   n[j]+=1;total+=table[j];conc+=table[j]*table[j];dom+=v;
  }
  double g=0,h=0;
  for(int j=0;j<=64;j++)if(n[j]){
   g+=n[j]*(1.-exp(-a*table[j]/total));
   h+=n[j]*(1.-exp(-b*table[j]/total));
  }
  if(mode&256){
   double m=clamp(total*total/conc,1.,double(N));
   g=m*(1.-exp(-a/m));h=m*(1.-exp(-b/m));
  }
  if(mode&512){
   double m=clamp(.7*freeCount+.3*N,1.,double(N));
   g=m*(1.-exp(-a/m));h=m*(1.-exp(-b/m));
  }
  if(mode&1024)g=.91*goal,h=.91*long0;
  if(mode&2048)g=.78*goal,h=.78*long0;
  if(mode&4096)g=goal;
  if(mode&8192)h=long0;
  if(mode&16384)g*=1.09;
  if(mode&32768)h*=1.11;
  double w=weight;
  if((mode&65536)&&f<.40)w=0;
  if((mode&131072)&&f>.48)w=0;
  if(mode&262144)w*=.4+1.15*f;
  if(mode&524288)w*=1.4-f;
  if(mode&1048576)w=0;
  aim=clamp(goal+w*(g-goal),.37*goal,min(1.6*goal,double(N)));
  forecast=clamp(long0+w*(h-long0),.37*long0,min(1.6*long0,double(N)));
  double*r=expected[min(3,int(f*4))];
  r[0]++;r[1]+=aim/goal;r[2]+=forecast/long0;r[3]+=changed/max(.1,goal);r[4]+=ac;r[5]+=dom/N;
  if(mode&2097152){
   if(!(total>0&&conc>0&&g>=0&&h>=0&&aim>0&&forecast>0&&aim<=N&&forecast<=N))abort();
   if(!(mode&(256|512|1024|2048|4096|8192|16384|32768))){
    double g0=0,h0=0;
    for(int u=0;u<N;u++){
     double v=rate[mirrored][u];
     if(mode&128)v=.5*v+.5*rate[!mirrored][u];
     double x=table[int(64*v+.5)]/total;
     g0-=expm1(-a*x);h0-=expm1(-b*x);
    }
    if(g>goal+1.e-6||h>long0+1.e-6||abs(g0-g)>1.e-6||abs(h0-h)>1.e-6)abort();
   }
   ++checks;
  }
  return aim;
 }
 void show(long it,long ac){
  fprintf(stderr,"hazel %d %ld %ld %d %d",mode,it,ac,rounds,checks);
  for(auto&v:expected)for(int j=1;j<6;j++)fprintf(stderr," %.5f",v[j]/max(1.,v[0]));
  fputc('\n',stderr);
 }
} hazel;
