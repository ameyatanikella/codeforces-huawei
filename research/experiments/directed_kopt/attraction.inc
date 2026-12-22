// Simultaneous positional guidance from promising neighbors. A job with
// strong evidence linking it to another region pays a linear price for
// each slot in the wrong direction. The sum of all position squares is
// constant, so a quadratic assignment to target slots also has this form.
struct Attraction{
 int mode=0;
 int aim[505]={};
 double force=0;
 long tested=0,checked=0;
 double size=0;
 void prepare(const Calendar&c,const float prob[][505]){
  if(!mode||N<50)return;
  double pos[505],weight[505],total[505];
  for(int i=0;i<N;i++)pos[i]=c.center[i];
  int runs=mode&16?4:mode&32?2:1;
  for(int k=0;k<runs;k++){
   fill_n(weight,N,.16);
   for(int i=0;i<N;i++)total[i]=weight[i]*c.center[i];
   for(int i=0;i<N;i++)for(int j=0;j<N;j++){
    double p=prob[i][j];
    if(p<.0004)continue;
    if(mode&64)p*=p;
    if(mode&128)p=sqrt(p);
    weight[i]+=p;total[i]+=p*(pos[j]-1.);
    weight[j]+=p;total[j]+=p*(pos[i]+1.);
   }
   for(int i=0;i<N;i++)pos[i]=clamp(total[i]/weight[i],double(lo[i]),double(hi[i]));
  }
  for(int i=0;i<N;i++){
   double d=pos[i]-c.center[i],anchor=(lo[i]+hi[i])*.5;
   double x=mode&1?pos[i]-N*.5:mode&2?c.center[i]-N*.5:mode&4?anchor-N*.5:mode&8?pos[i]-anchor:d;
   if(mode&256)x/=sqrt(.08+c.spread[i]*16./(N*N));
   aim[i]=int(round(x*2048./N));
  }
 }
 void price(double f,double unit){
  double slope=mode&512?.88:mode&1024?8.5:mode&2048?18.:mode&4096?42.:3.2;
  if(mode&8192)slope=-slope;
  if(mirrored)slope=-slope;
  force=slope*unit/(N*2048.)*clamp(((mode&16384?.595:.925)-f)*4.,0.,1.);
 }
} attraction;
