// A quadratic displacement penalty relative to a time-varying set of
// reference ranks. Because every permutation has the same sum of squared
// ranks, the score change is bilinear in the displaced groups.
struct Current{
 int mode=0,memo=0,samples=0,updates=0;
 double amp=0,next=0,lag=0,mass=0,step=0,nextStep=0,error=0;
 double mu[505]={},spread[505]={},speed[505]={};
 void init(){
  mode=atoi(envs("MODE","0"));step=mode&1?.005:mode&2?.071:.019;
  lag=mode&4?.045:mode&8?.54:.185;
  next=mode&16?.05:mode&32?.45:.245;
 }
 void flip(){
  for(int i=0;i<N;i++)mu[i]=N-1-mu[i],speed[i]*=-1,centers[i]=0;
  mass=0;nextStep=0;
 }
 void sample(State&s,double f,double unit){
  if(f<.02)return;
  for(int i=0;i<N;i++){
   int u=s.p[i];
   if(!samples)mu[u]=i,spread[u]=.08*N;
   speed[u]+=.3*(lag*(i-mu[u])-speed[u]);
   mu[u]+=lag*(i-mu[u]);spread[u]+=lag*(abs(i-mu[u])-spread[u]);
  }
  samples++;
  if(f<next||f<nextStep)return;
  ++updates;
  nextStep=f+step;
  double factor=mode&64?.36:mode&128?2.5:1.;
  if(mode&256)factor=-factor;
  if(mode&512)factor*=((updates%2)?1.:-1.);
  double late=clamp(((mode&1024?.74:.946)-f)*8.,0.,1.);
  factor*=late;
  for(int i=0;i<N;i++){
   int u=s.p[i];
   double ref=mu[u];
   if((mode&2048)&&!BEST.p.empty())ref=BEST.pos[u];
   if(mode&4096)ref=i;
   if(mode&8192)ref+=speed[u]*9.;
   double strength=mode&16384?min(1.,(.038*N)/(1+spread[u])):1.;
   if(mode&32768)strength=clamp(spread[u]*17./N,.10,1.);
   if(mode&65536)ref-=i;
   if(mode&131072)ref=clamp(ref+2*speed[u],i-N*.08,i+N*.08);
   centers[u]=round((ref*strength+(mode&65536?0.:i*(1.-strength)))*16);
   error+=abs(i-ref);
  }
  mass=factor*unit/(16.*N*N);s.refreshRanks();
 }
 inline double delta(const State&s,const Move&m)const{
  if(!mass)return 0.;
  int a=m.a,b=m.b,c=m.c+1;
  if(!m.type)return shift(s,a,b,c);
  if(m.type==1)return double(centers[s.p[a]]-centers[s.p[m.c]])*(m.c-a)*mass;
  return mass*((s.rank0[b]-s.rank0[a])*(c-b)+(s.rank0[m.j]-s.rank0[b])*(c-m.j-b+a)+(s.rank0[c]-s.rank0[m.j])*(a-m.j));
 }
 inline double shift(const State&s,int a,int b,int c)const{
  return mass*((s.rank0[b]-s.rank0[a])*(c-b)-(s.rank0[c]-s.rank0[b])*(b-a));
 }
 void show(){fprintf(stderr,"current %d %d %.5f\n",samples,updates,error/max(1,updates*N));}
} current0;
