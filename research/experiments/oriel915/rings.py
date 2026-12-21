from replay import *
def program():
 return rep(inc('replay'),'  crossDP.width=','  for(int i=0;i<N;i++)printf(','''  double base=s.F(),start=elapsed(),stop=start+TL;
  prepareIncoming();rings.flags=option;
  rings.H=atoi(envs("H","7"));rings.reach=atoi(envs("REACH","5"));rings.gate=atof(envs("GATE",".22"));
  rings.flex=atoi(envs("FLEX","3"));rings.degree=atoi(envs("DEG","21"));rings.branch=atoi(envs("DEGREE","6"));
  bool again=true;
  while(elapsed()<stop&&again){
   again=rings.scan(s,rng,stop)||(option&2);
  }
  fprintf(stderr,"done %d %d %d %.7f %.9f %.10f\\n",rings.loops,rings.gains,rings.tried,elapsed()-start,BEST_F-base,100*exp(base)/U);
''')
if __name__=='__main__':compile_replay(inc('rings'),program(),'rings')
