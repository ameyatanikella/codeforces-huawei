// Follow changes of the mix along the plane of constant score.
// These weights affect acceptance during the walk only.
struct Pendulum {
 int mode=0;
 double mean[3]{},bill=1.,risk=2.e-6;
 bool ready=false;
 void update(const State&s,double f){
  double val[3]={logq(s.G),-s.cost*INV_B,-.002*s.E},d[3],mu=0;
  double a=mode&32?.35:mode&64?.018:.085;
  for(int i=0;i<3;i++){
   if(!ready)mean[i]=val[i];
   d[i]=val[i]-mean[i];mu+=d[i]/3.;
   mean[i]+=a*d[i];
  }
  ready=true;
  for(auto& e:d)e-=mu;
  double norm=sqrt(d[0]*d[0]+d[1]*d[1]+d[2]*d[2]);
  double len=max(.0015,norm);
  if(mode&4){
   double angle=6.283185307179586*f*(mode&32?8.:mode&64?2.:4.);
   if(mode&1024)angle=-angle;
   for(int i=0;i<3;i++)d[i]=cos(angle+2.0943951023931953*i);
  }
  else for(auto& e:d)e*=(mode&2?-1.:mode&1?1.:0.)/len;
  double b=(mode&8?.285:mode&16?.065:.14);
  double fade=clamp(((mode&4096?.925:.775)-f)*6.,0.,1.);
  double r=b*fade*clamp((f-.035)*13.,0.,1.);
  double v=1./(1.+r*d[0]);
  bill=(mode&128)?1.:(1.+r*d[1])*v;
  risk=2.e-6*((mode&256)?1.:(1.+r*d[2])*v);
  CHECK
 }
 void stop(){bill=1.;risk=2.e-6;}
} pn;
