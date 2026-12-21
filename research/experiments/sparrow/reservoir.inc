// Charge the change in overflow at a common rate across all steps
// of a chain. Only the working order may have an unpaid balance.
struct Reserve {
 int mode=0;
 bool active=false;
 ll ceiling=0;
 double slope=0,level=0,maximum=0,crossings=0,n=0;
 void begin(double scale){
  maximum=scale*(mode&2?.19:mode&4?1.9:.67);
  level=mode&256?.35:mode&512?3.2:1.1;
  ceiling=B;
 }
 void advance(const State&s,double f,long it){
  double stop=mode&64?.76:mode&128?.963:.91;
  active=(mode&32767)&&f<stop;
  if(!active){slope=0.;ceiling=B;return;}
  double decay=clamp((stop-f)*6.,0.,1.);
  if(s.cost>B)crossings++;
  n++;
  if(it&&!(it&4095)){
   if(!(mode&32)){
    double target=(mode&8?.04:mode&16?.49:.21)*decay;
    level=clamp(level*exp(.19*(crossings/n-target)),.10,32.);
   }
   crossings=n=0.;
  }
  slope=(level+(1.-decay)*6.)*INV_B;
  ceiling=B+ll(B*maximum*decay);
 }
 double charge(ll cost)const{
  return slope*max(0LL,cost-B);
 }
 double delta(ll old,ll dc)const{
  if(dc>0&&old+dc>ceiling)return -numeric_limits<double>::infinity();
  if(!active||(mode&1024))return 0.;
  return charge(old)-charge(old+dc);
 }
} reserve0;
