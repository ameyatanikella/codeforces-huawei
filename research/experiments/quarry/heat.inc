 int mask=atoi(envs("TARGET","1")),period=atoi(envs("PERIOD","48"));
 double amp=atof(envs("AMP","1.32")),portion=atof(envs("PART","0.22"));
 double heat[506]={};
 int change[506]={};
 uint64_t prior[505]={};
 RNG gen{7253859};
 void track(const State&s,double f){
  if(net.n==0&&heat[0]==0)fill_n(heat,N+1,1.);
  if(f<net.next||f<begin||net.n>=net.size)return;
  uint64_t a=0;
  for(int i=0;i<N;i++){
   a^=net.key[s.p[i]];
   change[i]+=a!=prior[i];prior[i]=a;
  }
  if(net.n%period)return;
  int len=max(3,int(portion*N)),p=0;
  double peak=-1.e50;
  for(int h=0;h<(mask?12:1);h++){
   int i=gen.range(N-len+1),z=0;
   for(int j=i;j<i+len;j++)z+=min(period/2,change[j]);
   double rank=z*mask+gen.uni()*.04*period*len;
   if(rank>peak)peak=rank,p=i;
  }
  fill_n(change,N,0);
  double x=1+(amp-1)*clamp((.953-f)*6.,0.,1.);
  fill_n(heat,N+1,1.-min(.3,.45*portion*(x-1.)));
  fill_n(heat+p,len,x);
 }
