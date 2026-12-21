// A bounded empirical correction to the objective used during the walk.
// First sample edges at higher temperature. Freeze that distribution and
// use the evidence in an intermediate phase only. The stored answer is
// always judged on the original objective including its actual cost.
struct Amber{
 int n=0,mode=0,by=0,old=0;
 float count[505][505];
 double last=0;
 bool active=false;
 void init(){mode=atoi(envs("MODE","0"));}
 double value[505][505];
 void observe(const State&s,long it,double f){
  if((it&(mode&1?255:1023))||f>(mode&2?.105:mode&4?.35:mode&8?.6:.225))return;
  ++n;
  double w=mode&16?1.:.1+f*5.;
  last+=w;
  for(int t=1;t<N;t++){
   int a=s.p[t-1],b=s.p[t];if(mirrored)swap(a,b);
   count[a][b]+=w;
  }
 }
 void project(double fraction){
  if(!n||old==n)return;
  old=n;
  for(int i=0;i<N;i++)for(int j=0;j<N;j++){
   double r=count[i][j]/last;
   value[i][j]=mode&32?sqrt(r):mode&64?clamp(4*r,0.,1.):mode&128?min(1.,30.*r):log(1.+500*r)*.19;
  }
 }
 double fix(int a,int b,double loss,double f,double unit)const{
  double e=mirrored?value[b][a]:value[a][b];
  double z=e-.35;
  double d=clamp(loss/unit,-.4,.5);
  if(mode&256)z=clamp(z+2.2*d,-.8,1.1);
  if(mode&512)z=.83*z+min(0.,2.3*d);
  if(mode&1024)z=e*max(0.,4.*d);
  if(mode&2048)z=clamp(e*3.,0.,1.);
  if(mode&4096)z=clamp(1.4-abs(e-.5)*2.8,-.5,1.);
  if(mode&8192)z=-z;
  double amp=mode&16384?.019:mode&65536?.083:mode&131072?.15:.043;
  double fade=clamp(((mode&262144?.68:mode&524288?.96:.842)-f)*6.,0.,1.);
  if(mode&1048576)fade*=clamp((f-.55)*8.,0.,1.);
  if(mode&2097152)fade*=f<.47?-1.:1.;
  if(mode&4194304)fade*=f<.47?1.:-1.;
  if(mode&8388608)fade*=((int(f*14)&1)?-1.:1.);
  return amp*fade*clamp(z,-1.,1.)*unit;
 }
} amber;
