// Scale the clock of one walk using its measured energy fluctuations.
// The state with penalties is never eligible to bypass offerBest.
struct ProgressClock{
 static constexpr int Q=16;
 struct Value{double u,c,d;};
 Value track[Q];
 int count=0,style=atoi(envs("MODEL","1"));
 double turn=atof(envs("TURN","0")),weight=atof(envs("EFFECT",".84")),bias=atof(envs("BEND","0"));
 double hold=atof(envs("EMA",".095"));
 double time=0,at=0,rate=1.,next=0.,shortV=.64,longV=.64,duration=.0016,trigger=-1;
 double minRate=5,maxRate=0,reached[4]={};int band=0;
 double progress(double wall){
  wall=clamp(max(wall,time),0.,1.);
  double spread=.60*wall*(1.-wall);
  double cur=clamp(at+rate*(wall-time),wall-spread,wall+spread);
  time=wall;at=cur;
  while(band<4&&wall>=.2*(band+1))reached[band++]=cur;
  return cur;
 }
 void observe(const State&s,int failures,double price,double pressure,double invT){
  int tick=count++&(Q-1);
  track[tick]={s.F(),s.cost*INV_B,double(failures)};
  if(count>1)duration+=.09*(clamp(time-next,.00005,.02)-duration);
  next=time;
  if(count<=8)return;
  auto value=[&](int h){
   auto &r=track[(tick+Q-h)&(Q-1)];
   return r.u-(price-1.)*r.c-pressure*r.d;
  };
  auto variance=[&](int h){
   double d=(value(0)-2*value(h)+value(2*h))*invT;
   return min(3.,d*d/(6*N));
  };
  shortV+=hold*(variance(1)-shortV);longV+=hold*(variance(4)-longV);
  double lag=clamp(sqrt((longV+.01)/(shortV+.01)),.75,2.);
  double resistance=sqrt(longV)*lag*sqrt(700*duration);
  double expected=.86;
  if(style==2){resistance=sqrt(shortV);expected=.82-.61*at;}
  if(style==3){resistance=lag;expected=1.10;}
  if(style==4){resistance=.70+.20*cos(6.28318530718*(at-.58));expected=.70;}
  if(style==5){resistance=sqrt(longV)*lag;expected=.73;}
  double speed=style?weight*clamp(log(expected/max(.03,resistance)),-.65,.65):0.;
  rate=exp(speed+bias*(1.-2.*at));
  minRate=min(minRate,rate);maxRate=max(maxRate,rate);
  if(turn>0&&trigger<0&&at>=.13&&at<origin&&shortV<turn*turn)trigger=origin=at;
 }
};
