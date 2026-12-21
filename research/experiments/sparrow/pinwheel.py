from vireo import *
def pinwheel(z):
 def sub(a,b):
  nonlocal z
  assert z.count(a)==1,a
  z=z.replace(a,b)
 sub('static void anneal(',(d/'pinwheel.inc').read_text()+'\nstatic void anneal(')
 sub(' const double curve=0.11,',' spin0.init(deadline);\n const double curve=0.11,')
 sub('   if(soft&&frac>=archStart','''   if(soft&&!(iters&(spin0.period-1))&&spin0.go(s,win,frac,deadline,price,pressure,1./invT))++accepted;
   if(soft&&frac>=archStart''')
 sub('purse.reset();closeWindows();','spin0.show(iters,accepted);purse.reset();closeWindows();')
 return z
if __name__=='__main__':
 z=pinwheel(vireo());assert z.count('{')==z.count('}')
 (b/'pinwheel.cpp').write_text(z)
