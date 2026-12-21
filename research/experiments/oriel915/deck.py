from replay import *
def program():
 return rep(inc('replay'),'  crossDP.width=','  for(int i=0;i<N;i++)printf(','''  double base=s.F(),start=elapsed(),stop=start+TL;
  prepareIncoming();for(int i=0;i<N;i++)rerank(s,i);
  deck.mode=option;deck.wid=atoi(envs("W","5"));deck.kmax=atoi(envs("LEN","4"));deck.degree=atoi(envs("DEG","7"));
  while(elapsed()<stop)deck.run(s,rng);
  fprintf(stderr,"done %d %d %d %.7f %.9f %.10f\\n",deck.runs,deck.wins,deck.attempt,elapsed()-start,BEST_F-base,100*exp(base)/U);
''')
if __name__=='__main__':compile_replay('HX\n'+inc('deck')+'LX\n',program(),'deck')
