// An edge can either be joined for its exact benefit or be provisionally
// split into two ports. The split state has an adjustable fee. Integrate out
// the binary choice at the current temperature, then price each rotation by
// summing its three edge differences. Only the exact score enters BEST.
struct Ports{
 int mode=0,chosen=0,updated=0,seen=0;
 double temperature=0,shadow=0,discount=0,live=0,total=0;
 int tail[505];
 void prices(const State&s,double frac,double rate,double unit,double level,double&hurdle,double&strength,double&limit){
  double inv=1./unit;
  temperature=min(.22,rate*inv)*(mode&1?.41:mode&2?1.52:.85);
  if(mode&4)temperature=.00001;
  double x=clamp((.955-frac)/.60,0.,1.);
  double population=(mode&8?.11:mode&16?.026:.055)*N;
  if(!(mode&32))population*=.11+.89*x;
  if(mode&64)population=sqrt(double(N))*(x+.1);
  if(mode&128)population*=1.45;
  if(mode&256)population*=.5;
  double expected=0;
  auto quality=[&](int u,int v){
   uint32_t e=junction[u][v];
   return inv*(res[u]+bid[v]-(e&524287)*.001*s.invQG+(e>>19)*.000002);
  };
  double l=.005,r=1.06;
  for(int i=0;i<9;i++){
   double x=.5*(l+r);
   expected=0;
   for(int j=1;j<N;j++){
    double loss=quality(s.p[j-1],s.p[j]);
    expected+=1./(1.+exp(clamp((x-loss)/temperature,-12.,12.)));
   }
   if(expected>population)l=x;
   else r=x;
  }
  if(!updated)shadow=l;
  else shadow+=(l-shadow)*(mode&512?.80:.35);
  double weight=mode&1024?.25:mode&2048?1.:.64;
  if(!(mode&4096))hurdle+=(unit*shadow-hurdle)*weight;
  if(mode&8192)strength=min(.995,strength*1.148);
  if(mode&16384)limit=1.09*unit;
  ++updated;discount+=hurdle*inv;
 }
 double refund(double gap,double unit,double limit){
  if(mode&4)return clamp(gap,0.,limit);
  double a=unit*temperature;
  // Softplus approximation on a compact interval with matching slopes.
  // Clamp the final subsidy so unreachable arcs cannot drive the walk.
  double k=2.75*a;
  double x=clamp(gap+k,0.,2*k);
  return min(limit,x*x/(4*k)+max(0.,gap-k));
 }
 void snapshot(const State&s,float data[][505]){
  chosen=0;
  if(!mode)return;
  ++seen;
  for(int i=1;i<N;i++){
   int a=s.p[i-1],b=s.p[i];
   if(data[a][b]>.063*scal)tail[chosen++]=a;
  }
  live+=chosen;
 }
 int pick(int u,unsigned long long r){
  if(!chosen||!(mode&32768))return u;
  unsigned idx=(r>>19)&65535;
  return ((r>>10)&7)<(unsigned)(mode&65536?1:3)?tail[(idx*chosen)>>16]:u;
 }
} ports;
