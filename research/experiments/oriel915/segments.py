from replay import *
def program():
 return rep(inc('replay'),'  crossDP.width=','  for(int i=0;i<N;i++)printf(','''  double base=s.F(),start=elapsed(),stop=start+TL;
  RunBeam&r=runbeam;
  r.width=atoi(envs("W","256"));r.depth=atoi(envs("DEP","10"));r.hop=atoi(envs("HOP","3"));r.deg=atoi(envs("K","10"));
  int span=atoi(envs("SPAN","92"));r.mode=option;
  r.jitter=atof(envs("JET",".04"));r.bias=atof(envs("BIAS",".11"));
  do{
   int len=min(N,min(125,span/2+rng.range(span)));int a=rng.range(N-len+1);
   runbeam.step(s,rng,a,a+len,stop);
  }while(elapsed()<stop);
  fprintf(stderr,"done %d %d %lld %.7f %.9f %.10f\\n",r.calls,r.wins,r.tried,elapsed()-start,BEST_F-base,100*exp(base)/U);
''')
if __name__=='__main__':compile_replay(inc('segments'),program(),'segments')
