// Allocate the thermal budget unequally across jobs. Track both
// persistent joins and regions of the route with little turnover.
// The persistent search objective and final comparison do not change.
struct Zone{
 int mode=0,prev[505],place[505],epoch=0;
 int lastSeen[505],base=0;
 double live[505],ratio[505],weak[505],raw[505],density[505];
 double mult=1,unit=0;
 ll hits=0,ok=0;
 double total=0,other=0;
 void reset(){
  mode=atoi(envs("MODE","0"));epoch=0;
  for(int i=0;i<=N;i++){
   prev[i]=-1;live[i]=weak[i]=.2;lastSeen[i]=0;ratio[i]=1.;place[i]=0;
  }
 }
 void look(const State&s,double t){
  epoch++;
  double rate=mode&1?.33:mode&2?.037:.12;
  double a=0,b=0;unit=.001+38*min(.01,s.invQG);
  for(int i=0;i<N;i++){
   int u=s.p[i],v=s.at(i+1);
   bool change=v!=prev[u];prev[u]=v;
   if(change)lastSeen[u]=epoch;
   double z=change;
   if(mode&4)z=min(1.,abs(i-place[u])/8.);
   else if(mode&8)z=z*.57+.43*min(1.,abs(i-place[u])/8.);
   place[u]=i;live[u]+=rate*(z-live[u]);
   double loss=v<0?0.:(res[u]+bid[v]-sv(u,v)*s.invQG+.002*rv(u,v))/unit;
   loss=clamp(loss,-1.,1.);
   weak[u]+=rate*(loss-weak[u]);
   a+=live[u];b+=weak[u];raw[u]=loss;
  }
  a/=N;b/=N;
  for(int i=0;i<N;i++){
   int u=s.p[i];
   double e=.45*log((a+.09)/(live[u]+.09));
   if(mode&16)e=clamp((epoch-lastSeen[u])*.018,0.,.65)-.14;
   double w=clamp((raw[u]-b)*2.0,-.47,.47);
   if(mode&32)w=clamp((raw[u]-weak[u])*2.,-.5,.5);
   double x=e;
   if(mode&64)x+=w;
   if(mode&128)x=w;
   if(mode&256)x-=w;
   if(mode&512)x=e*clamp(.55+3.*(weak[u]-b),.0,1.3);
   if(mode&1024)x=sin((i*(mode&2048?4.:1.)/N-epoch*(mode&4096?.1:.018))*6.283185307)*.45;
   if(mode&8192)x=-x;
   density[i]=x;
  }
  int r=mode&16384?5:mode&32768?14:0;
  double g=0,sum=0;int h=0;
  double k=mode&65536?.35:mode&131072?1.35:.75;
  if(mode&262144)k*=clamp((t-.32)*4.,0.,1.);
  if(mode&524288)k*=clamp((.6-t)*4.,0.,1.);
  if(mode&1048576)k=0;
  k*=clamp((.985-t)*12.,0.,1.);
  for(int i=0;i<N;i++){
   while(h<=i+r&&h<N)g+=density[h++];
   if(i>r)g-=density[i-r-1];
   double e=g/(h-max(0,i-r));
   if(mode&2097152)e=.5*e+.5*density[i];
   sum+=(ratio[s.p[i]]=exp(clamp(k*e,-.65,.61)));
  }
  for(int i=0;i<N;i++)ratio[i]*=N/sum;
 }
 void select(int u,int v){
  mult=ratio[u];
  if((mode&4194304)&&v>=0)mult=.5*(mult+ratio[v]);
  hits++;total+=mult;
 }
 void accept(){other+=mult;ok++;}
 void show(ll it,ll n){fprintf(stderr,"zone %lld %lld %lld %lld %.7f %.7f\n",it,n,hits,ok,total/max(1LL,hits),other/max(1LL,ok));}
} zone;
