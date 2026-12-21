// Measure how much an exploratory walk is giving up compared with
// the best legal route at the *current* prices and violation penalties.
// This makes comparisons invariant to changes of orientation or prices.
struct HighWater{
 int mode=0;
 double rate=1.,load=0.,room=1.;
 TEST
 double deferred(const State&s)const{
  double x=0;
  if(relief.strength)for(int i=1;i<N;i++)x+=relief.rebate[s.p[i-1]][s.p[i]];
  return x;
 }
 void sample(const State&s,const WindowPenalty&w,double f,double price,double pressure,double invT){
  if(BEST.p.empty()||f<.30||f>.985)return;
  double raw=BEST_F-s.F();
  double adjusted=raw+pressure*w.total+(price-1.)*(s.cost-BEST.cost)*INV_B;
  if(!(mode&512))adjusted+=deferred(BEST)-deferred(s);
  double scale=1./invT;
  double den=scale*(1.+sqrt(double(N)));
  double gap=adjusted/den;
  double point=(mode&4)?.28:(mode&8)?2.5:1.;
  double correction=clamp(gap/point,0.,3.);
  load+=.175*(correction-load);
  double phase=clamp((f-((mode&16)?.32:(mode&32)?.78:.56))*8.,0.,1.);
  double slope=mode&128?.95:mode&256?.24:.51;
  double amount=(mode&1024)?0.:1.;
  double change=clamp(slope*(amount-load),-.95,.62)*phase;
  rate=mode&1?exp(change):1.;
  room=(mode&2)&&phase>0?scale*max(.15,2.25+5.*(1.-phase)+2.*(point-gap)):1.;
  LOG
 }
} highWater;
