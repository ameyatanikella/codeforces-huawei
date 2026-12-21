from falcon import *
from build import probe
def audit():
 x=probe(falcon(),(d/'fringe.inc').read_text()+'\n'+(d/'fringe_audit.inc').read_text(),'auditPairs(cur);')
 assert x.count('auditPairs(cur);')==1
 return x
if __name__=='__main__':(b/'fringeProbe.cpp').write_text(audit())

def live(z):
 z=z.replace('static void anneal(', (d/'fringe.inc').read_text()+'\n'+(d/'fringe_live.inc').read_text()+'\nstatic void anneal(')
 z=z.replace(' const double curve=0.11,',' fringeLive.init(deadline);\n const double curve=0.11,')
 z=z.replace('   if(soft&&frac>=archStart', '''   if(soft&&fringeLive.tryit(s,win,frac,iters,price,pressure,1./invT))++accepted;
   if(soft&&frac>=archStart''')
 z=z.replace('purse.reset();closeWindows();','fringeLive.show(iters,accepted);purse.reset();closeWindows();')
 assert all(k in z for k in ['fringeLive.init','fringeLive.tryit','fringeLive.show'])
 return z
if __name__=='__main__':(b/'fringe.cpp').write_text(live(falcon()))
