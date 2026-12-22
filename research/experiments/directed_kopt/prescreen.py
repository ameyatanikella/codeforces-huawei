from common import *
import guided,ports,beliefcheck,beliefsearch,interact,double
if __name__=='__main__':
 names=[]
 for n,src in [('lkports',ports.develop()),('lkguided2',guided.build()),('lkbeliefcheck',beliefcheck.model()),('lkbelief',beliefsearch.model()),('lkmix',interact.generate()),('lkdouble',double.rev())]:
  write(n,src);names.append(n)
 def verify(n):
  q=sp.run(['g++-16','-std=c++23','-march=native','-fsyntax-only',k/(n+'.cpp')],stdout=sp.PIPE,stderr=sp.STDOUT)
  if q.returncode:print(q.stdout[:620])
  print(n,'syntax',q.returncode,flush=True)
 with ThreadPoolExecutor(4)as pool:list(pool.map(verify,names))
