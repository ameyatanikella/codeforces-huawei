struct Incline{
 int mode=0;
 double phase=0,cap=0,w=0;
 ll seen=0;
 double raw=0,delta=0,up=0;
 const double *q=nullptr;
 void init(){
  mode=atoi(envs("MODE","0"));
  w=mode&16?.36:mode&32?1.:mode&64?1.32:.74;
  cap=mode&128?.13:mode&256?.63:.32;
  q=slopes[(mode&15)%12];
 }
 bool enabled(int depth){
  if(!depth||(mode&512))return false;
  if((mode&1024)&&depth!=prevDepth)return false;
  if((mode&2048)&&depth==prevDepth)return false;
  if((mode&4096)&&phase<.38)return false;
  if((mode&8192)&&phase>.66)return false;
  return true;
 }
 double eval(const Move&m,double debt,double old,double price,double press,double x,double y,double z,double caution,bool hist,bool from,bool edge){
  double unit=1./scal;
  double hi=max({x,y,z})*unit,low=min({x,y,z})*unit,mid=(x+y+z)*unit-hi-low;
  double d=debt*unit,a=old*unit;
  if((mode&16384)&&a<-extension*unit)return old;
  double h=q[4]+phase*q[36],l=q[5]+phase*q[37];
  double v=h*d+l*hi+q[6]*mid+q[7]*low+q[8]*min(.7,.9*hi);
  v+=q[10]*clamp(m.dC*price*INV_B*unit,-1.,1.)+q[11]*clamp(press*unit,-1.,1.);
  v+=q[12]*hist+q[18]*caution+q[32]*min(0.,d+hi);
  int i=m.a,j=m.b,k=m.c+1;
  bool one=j-i==1||k-j==1;
  v+=q[14]*min(100,k-i)*.01+q[29]*one;
  if((mode&15)%12<4){
   double seam=from?x:y;
   // The requested arc xi -> yj is the first term whether g is
   // the requested outgoing or incoming side. Recover the cut at g.
   v+=q[13]*min(1.,.25*min(j-i,k-j))+q[15]*(i==0||k==N)+q[33]*min(0.,d+mid);
   v+=q[28]*(seam*unit==hi)+q[30]*edge;
  }
  double c=q[12]*.25+q[14]*.27+q[29]*.54;
  c+=-.29*h+.34*l+.306*q[8]+.095*q[6]-.027*q[7];
  double slope=max(.65,h+.56*q[32]+.15*q[33]);
  double goal=(v-c)/slope;
  if(caution>0&&!(mode&32768))goal-=caution;
  double out=w*(goal-a);
  if(mode&65536)out-=.075;
  if(mode&131072)out+=.075;
  if(mode&262144)out*=.36+phase;
  if(mode&524288)out*=1.42-phase;
  if(mode&1048576)out=-out;
  seen++;raw+=a;delta+=out;up+=out>0;
  return old+max(-cap,min(cap,out))*scal;
 }
 void show(ll it,ll ok){fprintf(stderr,"incline %lld %lld %lld %.5f %.5f %.5f\n",it,ok,seen,raw/max(1LL,seen),delta/max(1LL,seen),up/max(1LL,seen));}
} incline;
