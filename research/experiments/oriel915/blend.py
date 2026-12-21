from replay import *
def run():
 return rep(inc('replay'),'  crossDP.width=','  for(int i=0;i<N;i++)printf(','''  double base=s.F(),start=elapsed(),stop=start+TL;
  auto &z=blend0;z.lim=atoi(envs("DEP","8"));
  int steps=option==1?1:net.n;
  if(!option)steps=min(net.n,atoi(envs("M","165")));
  bool again=true;
  while(again&&elapsed()<stop){
   again=false;
   for(int i=0;i<steps&&elapsed()<stop;i++){
    if(z.use(s,net.p[i],stop,rng))again=true;
   }
  }
  fprintf(stderr,"done %d %d %lld %.7f %.9f %.10f\\n",z.calls,z.chose,z.tries,elapsed()-start,BEST_F-base,100*exp(base)/U);
''')
if __name__=='__main__':compile_replay(inc('blend'),run(),'blend')
