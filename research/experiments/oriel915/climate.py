"""Feedback using reachable edges instead of the raw vertex count, and
treating visits to previously fixed states as partial activity."""
from surge import *
def climate(z=None):
 z=z or surge()
 z=one(z,' double reflect=.385;', ''' double reflect=.385;
 int regulation=atoi(envs("MODE","0"));
 double loAct=atof(envs("LOW",".47")), hiAct=atof(envs("HIGH",".84"));
 double amp=atof(envs("AMP",".22")), horizon=atof(envs("SPAN",".34"));
 double onset=atof(envs("FROM",".16")),release=atof(envs("TO",".89"));
 double power=atof(envs("POW","1"));
 double achieve=0,rateDur=0;
 double ts=.0,windowTotal=.0;
 int repetitions=0;
 double adjTarget=1.,allow=.0;
 int feasibleLinks=0,freeNodes=0;
 if(shortlist){
  for(int i=0;i<N;i++){
   feasibleLinks+=min(12,min(PREFN[i],nr[i]));
   freeNodes+=hi[i]>lo[i]+3&&PREFN[i]>4&&nr[i]>4;
  }
 }
 double mobility=clamp(freeNodes/double(N),.30,1.0);
''')
 z=one(z,'    int changes=0;', '''    double f=(frac-onset)/max(.01,release-onset);
    double inPhase=clamp(5*f,0.,1.)*clamp(6*(1.-f),0.,1.);
    if(shortlist&&mainPass){
     if(regulation&1)target*=pow(mobility,power);
     if(regulation&2)target*=1.+amp*inPhase;
     if(regulation&4){
      // Alternate periods of consolidation and exploration, slowing near the end.
      double wave=cos(6.283185307179586*f/horizon);
      target*=1.+amp*wave*inPhase;
     }
     if(regulation&8)target*=pow(clamp((2800000.*(t-start))/iters,loAct,1./loAct),power);
    }
    int changes=0;''')
 z=one(z,'    if(ema<0)ema=ratio;', '''    if(shortlist&&mainPass){
     if(regulation&16){
      double v=clamp((frac-onset)*3.5,0.,1.);
      double survival=0.;
      for(int u=0;u<N;u++)survival+=double(trust[u]>=14);
      double available=clamp(1.-survival/N,loAct,1.);
      ratio/=1.+(pow(available,power)-1.)*v;
     }
     if(regulation&32)ratio=exp(log(.05+ratio)*hiAct);
     if(regulation&64){
      if(frac<onset)ts=0.;
      else{
       double q=(s.F()-windowTotal)/(scale*sqrt(double(N)));
       if(ts)achieve+=.015*(q-achieve);
       windowTotal=s.F();ts=frac;
       double drag=clamp(achieve*40.,-.75,1.);
       ratio*=exp(-amp*inPhase*drag);
      }
     }
    }
    if(ema<0)ema=ratio;''')
 return z
if __name__=='__main__':build('climate',trial(climate()))
