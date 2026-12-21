from loon import *
from build import probe
def solve_live(z):
 def put(x,y):
  nonlocal z
  assert z.count(x)==1,(x,z.count(x))
  z=z.replace(x,y)
 put('static void anneal(',(d/'linden.inc').read_text()+'\nstatic void anneal(')
 put(' const double curve=0.11,',' linden.init(deadline);\n const double curve=0.11,')
 put('   if(soft&&frac>=archStart','''   if(soft&&!(iters&(linden.period-1))&&linden.go(s,win,frac,deadline,price,pressure,1./invT))++accepted;
   if(soft&&frac>=archStart''')
 put('purse.reset();closeWindows();','linden.show(iters,accepted);purse.reset();closeWindows();')
 return z
if __name__=='__main__':
 z=solve_live(dunlin())
 assert z.count('{')==z.count('}')
 (b/'linden.cpp').write_text(z)
 hook='linden.init(TL);linden.offline(cur,TL);'
 trial=probe(z,'',hook)
 assert hook in trial
 (b/'lindenTest.cpp').write_text(trial)
