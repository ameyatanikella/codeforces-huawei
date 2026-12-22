// A candidate rotation has three new joins and one of them may
// immediately be reopened. Preprice a weak join by its contribution
// during a repair. Only the screen sees these prices.
struct Rake{
 int mode=0,n=4,weight=14;double extra=.065,amount=.67,start=.12,stop=.955,head=0.,base=0.;
 struct Quote {float value,weak;};
 Quote quote[505][505];
 void update(const State&s,double frac){
  double a=.001*s.invQG,unit=.001+38*min(.01,s.invQG);
  double scale=frac>=start&&frac<stop?amount:0.;
  head=scale;
  base=extra*unit*clamp((frac-.05)*4.,0.,1.);
  for(int i=0;i<N;i++)for(int j=0;j<N;j++){
   uint32_t e=junction[i][j];
   double v=(e&524287)*a-(e>>19)*2.e-6;
   double bonus=(mode&1)&&relief.strength?relief.rebate[i][j]:0.;
   double loss=clamp(res[i]+bid[j]-v-bonus-.053*unit,0.,unit*.85);
   double replacement=scale*loss;
   if(mode&4){bonus+=replacement;replacement=0.;}
   quote[i][j]={float(v+bonus),float(replacement)};
  }
 }
} rake;
