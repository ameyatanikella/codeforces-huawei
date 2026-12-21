"""Maintain a collection with an explicit reward for coverage
and a price on solution aging, without changing feasibility."""
from skua import *
def canopy(z):
 def sub(x,y):
  nonlocal z
  assert z.count(x)==1,x
  z=z.replace(x,y)
 sub('struct Filter{',(d/'canopy.inc').read_text()+'\nstruct Filter{')
 sub(' const double curve=0.11,',' canopy.init();\n const double curve=0.11,')
 sub('   if(soft&&frac>=reflect','''   oldP=canopy.mode&16777216?2:canopy.mode&33554432?(frac<.45?2:4):3;
   if(soft&&frac>=reflect''')
 sub('     double f=s.F();\n     if(f>high){','''     double f=canopy.score(s,win.total,price,pressure);
     if(f>high){
      canopy.peakPenalty=win.total;''')
 sub('     if((iters&(chronicle.active?32767:131071))==0){','''     int schedule=chronicle.active?32768:131072;
     if(canopy.mode&67108864)schedule/=2;
     if((iters&(schedule-1))==0){''')
 sub('      recent.save(peak);chronicle.index();','      if(canopy.apply(peak,frac,price,pressure)){recent.save(peak);chronicle.index();}')
 sub('purse.reset();closeWindows();','canopy.show(iters,accepted);purse.reset();closeWindows();')
 return z
if __name__=='__main__':
 z=canopy(skua())
 assert z.count('{')==z.count('}')
 (b/'canopy.cpp').write_text(z)
