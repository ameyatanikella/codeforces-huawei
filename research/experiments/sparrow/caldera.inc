// Thermometers derived from score changes within equally spaced epochs.
// Apply the same current prices to both observations, so that merely
// lowering the penalty on cost cannot create a fictitious improvement.
struct Caldera{
 int mode=0,n=0,epochs=0,lastWindow=0;
 double quality=0,cost=0,loss=0,prev=0,local=0,heat=0,trend=0,mobility=0,drift=0;
 double total=0,steps=0,gain=0,integral=0,initial=0,bias=0,clock=0,last=.0;
 struct Point{double count=0,swap=0,heat=0,trend=0,live=0,temp=0,speed=0,signal=0;};
 Point logbook[8];
 void init(){mode=atoi(envs("MODE","0"));}
 void record(const State&s,int window,double price,double pressure,double invT){
  double score=s.F()+s.cost*INV_B,charge=s.cost*INV_B;
  if(n++){
   double d=(score-quality-price*(charge-cost)-pressure*(window-lastWindow))*invT;
   d=clamp(d,-64.,64.);
   gain+=d;steps+=1.;total+=d*d;
  }
  quality=score;cost=charge;lastWindow=window;
 }
 void observe(double f,int hits,double goal,double T,double unit){
  double norm=max(2.,goal);
  double raw=sqrt(total/norm),life=sqrt((hits+1.)/norm);
  double z=clamp(gain/(sqrt(total)+1.),-2.5,2.5);
  double x=clamp(log((raw+.09)/(life+.09)),-1.8,1.8);
  if(!epochs)heat=x,trend=z,drift=0.,mobility=life;
  heat+=.084*(x-heat);
  drift+=.021*(abs(x-heat)-drift);
  trend+=.09*(z-trend);
  mobility+=.08*(life-mobility);
  ++epochs;
  if(f<=.158)initial+=min(.10,1./epochs)*(heat-initial);
  double reference=initial;
  double h=clamp(heat-reference,-1.2,1.2);
  double y=clamp(trend,-.8,.8);
  double w=clamp((drift-.33)*2.6,-1.,1.);
  double u=clamp(log(.02+mobility),-1.,1.);
  double effect=0;
  switch(mode&15){
   case 0:effect=h;break;
   case 1:effect=y;break;
   case 2:effect=w;break;
   case 3:effect=h+y;break;
   case 4:effect=h+w;break;
   case 5:effect=w+y;break;
   case 6:effect=u;break;
   case 7:effect=h-u;break;
   case 8:effect=abs(y)-.11;break;
   case 9:effect=h+(u<-.2?-.26:0.);break;
   case 10:effect=y/(.12+abs(y));break;
   case 11:effect=w/(.17+abs(w));break;
   case 12:effect=clamp((h+y)*3.,-1.,1.);break;
   case 13:effect=h+u;break;
   case 14:effect=heat-.14;break;
   case 15:effect=0.;break;
  }
  double amp=mode&32?.34:mode&64?1.24:.73;
  double fade=clamp((f-(mode&128?.41:.14))*9.,0.,1.)*clamp(((mode&256?.73:mode&512?.993:.91)-f)*7.,0.,1.);
  effect*=fade*amp*((mode&16)?-1.:1.);
  double rate=clamp(effect,-.65,.65);
  double dt=max(0.,f-last);last=f;
  integral+=dt*rate;
  clock=clamp(integral*(1.-f),-.079,.079);
  bias=(mode&1024)?0.:rate;
  if(mode&2048)bias=clamp(6.3*clock,-.55,.55);
  prev=rate;
  auto &a=logbook[min(7,int(f*8))];
  a.count++;a.heat+=heat;a.trend+=trend;a.swap+=life;
  a.live+=drift;a.temp+=T/unit;a.speed+=clock;a.signal+=bias;
  total=steps=gain=0;
 }
 void show(long it,long ac){
  fprintf(stderr,"caldera %ld %ld %d %.6f\n",it,ac,n,initial);
  for(auto&x:logbook){
   double w=1./max(1.,x.count);
   fprintf(stderr,"probe %d %.4f %.4f %.4f %.4f %.4f %.4f %.4f\n",int(x.count),x.heat*w,x.trend*w,x.swap*w,x.live*w,x.temp*w,x.speed*w,x.signal*w);
  }
 }
} caldera;
