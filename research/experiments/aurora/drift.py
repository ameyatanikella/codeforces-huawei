# Dual time-scale feedback. Look beyond the immediately preceding
# batch to avoid cooling on reversible churn.
inject('static void anneal(State&s,RNG&rng,double deadline,double heat=1.0,double mu0=0.0){', '''
struct Drift{
 short lag[32][505];
 int at=0;
 double ema=-1;
 double observe(const State&s,int n,double goal,int changed,double target,double alpha,double mobile){
  int different=0,index=at++%n;
  for(int i=0;i<N;i++){
   int u=s.p[i],v=s.at(i+1);
   different+=lag[index][u]!=v;
   lag[index][u]=v;
  }
  if(at<=n)return 1.;
  double ratio=(different+.05*N)/(changed+.05*N);
  double ref=(N*(1.-exp(-target*8192*n*.46/N))+.05*N)/(goal+.05*N);
  double rel=clamp(ratio/ref,.35,2.5);
  if(ema<0)ema=rel;
  ema+=.17*(rel-ema);
  return pow(ema,alpha);
 }
} drift;''')
change('double reflect=.45;','''double reflect=.45;
 double sens=atof(envs("SENS",".65")),goalTune=atof(envs("GOAL","1.")),startLag=atof(envs("START",".28"));
 int tau=atoi(envs("TAU","8"));''')
change('    mirror(s,win,shortlist);', '    mirror(s,win,shortlist);drift.at=0;drift.ema=-1;')
change('if(mainPass&&shortlist)ratio*=flow.response;', '''if(mainPass&&shortlist){
     ratio*=flow.response;
     if(frac>=startLag)ratio*=goalTune*drift.observe(s,tau,goal,changes,target,sens,0.);
    }''')
