// A short memory of objective changes in units of a temperature.
// A rise earns room for a subsequent dip, which spends that allowance.
// Discount the memory per accepted transition, even if unrelated edges move.
struct Briar{
 int mode=0;
 double seed[4096],ledger=0,mult=1.,last=0,stiff=0,scale=0;
 long epoch=-1,updates=0,checked=0;
 double acc=0,drops=0,shifts=0,measure=0;
 int debt=0;
 void prepare(){
  mode=atoi(envs("MODE","0"));
  int law=mode&7;
  double g=law==1?.48:law==2?.74:law==3?1.23:law==4?1.6:law==5?.0:law==6?2.:1.;
  double total=0;
  for(int j=0;j<4096;j++){
   double x=-log((j+.5)/4096.);
   seed[j]=law==7?min(x,2.05):pow(x,g);
   total+=seed[j];
  }
  for(double&x:seed)x*=4096./total;
  scale=mode&128?.32:mode&256?.075:.176;
  stiff=mode&32?.956:mode&64?.53:.81;
 }
 void adjust(const State&s,int debt0,long count,double invT,double pressure,double frac){
  if(count==epoch)return;
  double here=s.F();
  if(epoch>=0){
   double flow=clamp((here-last+(debt-debt0)*pressure)*invT,-3.,3.);
   ledger=clamp(stiff*ledger+flow,-3.2,3.2);
   double value=(mode&8)?ledger:(mode&16)?-ledger:0.;
   mult=clamp(1.+value*scale,.42,1.84);
   if((mode&512)&&frac<.48)mult=1.;
   updates++;acc+=mult;drops+=flow<0;shifts+=fabs(flow);measure+=flow;
   if(mode&4096){
    if(!isfinite(ledger)||!isfinite(here)||mult<.42||mult>1.84)abort();
    checked++;
   }
  }
  last=here;debt=debt0;epoch=count;
 }
 void show(long it,long ac){
  fprintf(stderr,"briar %d %ld %ld %ld %ld %.6f %.6f %.4f %.4f\n",mode,it,ac,updates,checked,acc,drops,shifts,measure);
 }
} briar;
