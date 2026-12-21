from common import *
import replay
replay.b=b
replay.base=base
if __name__=='__main__':
 replay.build((d/'bridges.inc').read_text(),'bridges',r'''
 PREFN.assign(N,0);initQ(6);
 int w=atoi(envs("WIDTH","128")),len=atoi(envs("LENGTH","4"));
 for(int k=1;k<=len;k++){
  auto test=s;Bridges p;double t=elapsed();
  double delta=p.run(test,k,min(net.n+1,w));
  fprintf(stderr,"step %d %lld %lld %d %.10f %.10f %.7f\n",k,p.tests,p.visits,p.longSteps,delta,pts(test.p)-init,elapsed()-t);
 }
 ''')
