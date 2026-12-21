// The score is the sum of log quality, negative risk and negative cost.
// Two orthogonal directions preserve their sum to first order. Explore
// along one or both directions without changing saved orders' scores.
struct Latitude{
 int mode=0,n=0;
 double q=1.,e=1.,c=1.,amp=.071,start=.08,end=.77,freq=4.,d1=0,d2=0;
 struct Drift{
  double fast=0,slow=0,width=0,init=0;
  double velocity(double x,bool first,double unit){
   if(first)fast=slow=init=x,width=2.*unit;
   fast+=.17*(x-fast);slow+=.019*(x-slow);
   double r=fast-slow;
   width+=.041*(abs(r)-width);
   return clamp(r/(width+unit),-1.5,1.5);
  }
 } a,b;
 void init(){
  mode=atoi(envs("MODE","0"));
  amp=mode&32?.037:mode&64?.134:mode&128?.24:.071;
  start=mode&256?.0:mode&512?.34:.08;
  end=mode&1024?.54:mode&2048?.938:.77;
  freq=mode&4096?1.:mode&8192?10.:mode&16384?25.:4.;
 }
 void reset(){q=e=c=1.;}
 void update(const State&s,double t,double unit){
  double g=-log(s.invQG),r=-.002*s.E,k=-double(s.cost)*INV_B;
  double x=.5*(g-r),y=(g+r-2*k)/6;
  double v=a.velocity(x,!n,unit),w=b.velocity(y,!n,unit);
  n++;reset();if(t<start||t>=end)return;
  double h=(t-start)/max(.001,end-start);
  double f=6.28318530717959*freq*h;
  double u=sin(f),z=.57735027*cos(f);
  double p=0,l=0;
  switch(mode&15){
   case 0:p=u;break;
   case 1:p=1.;break;
   case 2:p=u;l=z;break;
   case 3:p=u;l=-z;break;
   case 4:p=cos(f);break;
   case 5:p=h<.5?1.:-1.;break;
   case 6:p=v;break;
   case 7:p=v;l=.57735027*w;break;
   case 8:l=.57735027*w;break;
   case 9:p=v>0.?1.:-1.;break;
   case 10:p=w;l=-.57735027*v;break;
   case 11:p=.5+u;break;
   case 12:p=.75*u;l=.43*u;break;
   case 13:p=.75*u;l=-.43*u;break;
   case 14:p=u>0?1.:-1.;break;
   case 15:break;
  }
  double f0=amp*min(1.,(1.-h)*3.5)*(mode&16?-1.:1.);
  if(mode&32768)f0*=min(1.,h*5.);
  if(mode&65536)f0*=sqrt(max(0.,1.-h));
  p*=f0;l*=f0;
  q=1.+p+l;e=1.-p+l;c=1.-2.*l;
  d1+=abs(p);d2+=abs(l);
 }
 void show(long it,long ac){
  fprintf(stderr,"latitude %ld %ld %d %.6g %.6g %.6g %.6g\n",it,ac,n,d1/n,d2/n,a.slow-a.init,b.slow-b.init);
 }
} latitude;
