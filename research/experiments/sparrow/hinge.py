from loon import *
def hinges(z):
 def sub(a,b0):
  nonlocal z
  assert z.count(a)==1,a
  z=z.replace(a,b0)
 sub('static void anneal(',(d/'hinge.inc').read_text()+'\nstatic void anneal(')
 sub(' const double curve=0.11,',' hinge.init(deadline);\n const double curve=0.11,')
 sub('   if(soft&&frac>=archStart','''   if(soft&&!(iters&(hinge.period-1))&&hinge.go(s,win,frac,deadline,price,pressure,1./invT))++accepted;
   if(soft&&frac>=archStart''')
 sub('purse.reset();closeWindows();','hinge.show(iters,accepted);purse.reset();closeWindows();')
 return z
if __name__=='__main__':
 z=hinges(dunlin());assert z.count('{')==z.count('}')
 (b/'hinge.cpp').write_text(z)
