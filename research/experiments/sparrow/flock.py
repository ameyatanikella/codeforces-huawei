from vireo import *
from build import probe
def flock(z):
 def sub(a,b):
  nonlocal z
  assert z.count(a)==1,a
  z=z.replace(a,b)
 sub('static void anneal(', (d/'flock.inc').read_text()+'\nstatic void anneal(')
 sub(' const double curve=0.11,',' flockTrial.init(deadline);\n const double curve=0.11,')
 sub('   if(soft&&frac>=archStart','''   if(soft&&!(iters&(flockTrial.period-1))&&flockTrial.attempt(s,win,frac,deadline,price,pressure,1./invT))++accepted;
   if(soft&&frac>=archStart''')
 sub('purse.reset();closeWindows();','flockTrial.report(iters,accepted);purse.reset();closeWindows();')
 return z
if __name__=='__main__':
 z=flock(vireo())
 assert z.count('{')==z.count('}')
 (b/'flock.cpp').write_text(z)
 z=probe(z,'','flockTrial.init(TL);flockTrial.audit(cur);')
 assert 'flockTrial.audit(cur)' in z
 (b/'flockTest.cpp').write_text(z)
