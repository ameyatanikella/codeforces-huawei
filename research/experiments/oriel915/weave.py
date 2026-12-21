from replay import *
def run():
 return rep(inc('replay'),'  crossDP.width=','  for(int i=0;i<N;i++)printf(','''  double base=s.F(),start=elapsed(),stop=start+TL;
  auto&z=weave;z.depth=atoi(envs("DEP","9"));z.width=atoi(envs("W","6"));
  z.branch=atoi(envs("VIS","640"));z.room=atoi(envs("PAIR","650"));
  z.mode=option;z.tol=atof(envs("TOL",".17"));z.hist=atof(envs("HIST",".26"));z.dist=atof(envs("DS",".08"));
  z.slack=atof(envs("LOSS",".18"));z.jitter=atof(envs("RND",".04"));
  do{
   z.run(s,rng,stop);
  }while(elapsed()<stop);
  fprintf(stderr,"done %d %d %lld %.7f %.9f %.10f\\n",z.calls,z.wins,z.tries,elapsed()-start,BEST_F-base,100*exp(base)/U);
''')
if __name__=='__main__':compile_replay(inc('weave'),run(),'weave')
