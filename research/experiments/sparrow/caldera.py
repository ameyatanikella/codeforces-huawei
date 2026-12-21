from falcon import *
def caldera(z):
 def sub(orig,repl):
  nonlocal z
  assert z.count(orig)==1,orig
  z=z.replace(orig,repl)
 sub('static void anneal(', (d/'caldera.inc').read_text()+'\nstatic void anneal(')
 sub(' const double curve=0.11,',' caldera.init();\n const double curve=0.11,')
 sub('   if(soft&&frac>=reflect','   if(soft&&!(iters&1023))caldera.record(s,win.total,price,pressure,invT);\n   if(soft&&frac>=reflect')
 sub('    double ratio=changes/(goal+.02);','''    double ratio=changes/(goal+.02);
    if(soft){
     caldera.observe(frac,changes,goal,1./invT,scale);
     ratio*=exp(caldera.bias);
    }''')
 sub('invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));','''double offset=(caldera.mode&1024)?caldera.clock:0.;
   invT=1.0/(T0*pow(Tend/T0,frac+offset)*exp(adj));''')
 sub('purse.reset();closeWindows();', 'caldera.show(iters,accepted);purse.reset();closeWindows();')
 return z
if __name__=='__main__':(b/'caldera.cpp').write_text(caldera(falcon()))
