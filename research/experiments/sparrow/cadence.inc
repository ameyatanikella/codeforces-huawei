// Estimate the fraction of the total budget used by an 8192-attempt
// interval. Bound a pause or an occasional global rebuild before
// updating the short and long means. Apply only on the main walk.
struct Cadence{
 int mode=0;
 double last=0,fast=0,slow=0;
 LOGS
 double measure(double t,double &target){
  double cost=max(1e-7,t-last);
  last=t;
  if(fast==0)fast=slow=cost;
  double clipped=clamp(cost,.38*fast,2.3*fast);
  fast+=.14*(clipped-fast);
  if(!(mode&32)||t<.19)slow+=(t<.19?.081:.014)*(fast-slow);
  double ref=slow;
  if(mode&8)ref=1./555;
  if(mode&16)ref=N/(460.*555);
  double q=clamp(fast/ref,.53,1.9);
  double a=mode&4?1.5:.75;
  if(mode&2)a=-a;
  double adjust=1;
  if(t>(mode&256?.48:.065)){
   if(mode&3)adjust=pow(q,a);
   if(mode&64)adjust*=pow(clamp(1.08-flow.nov,.58,1.04),.65);
  }
  REPORT
  target*=adjust;
  return mode&128?sqrt(q):1.;
 }
} cadence;
