from skua import *
def mark(z):
 def sub(x,y):
  nonlocal z
  assert z.count(x)==1,(x,z.count(x))
  z=z.replace(x,y)
 sub('struct Filter{',(d/'moraine.inc').read_text()+'\nstruct Filter{')
 sub(' const double curve=0.11,',' moraine.init();\n const double curve=0.11,')
 sub('     if(iters&&!win.total)++feasibleSamples;', '''     if(iters){
      if(!win.total)++feasibleSamples;
      moraine.sample(s,win,frac,control,pressure,invT);
     }''')
 sub('      control=clamp(control*exp(.10*(CH*.18-feasibleSamples/32.0)),.04,4.0);','      control=moraine.price(control,feasibleSamples,frac,1./invT,scale);')
 sub('purse.reset();closeWindows();','moraine.show(iters,accepted);purse.reset();closeWindows();')
 return z
if __name__=='__main__':
 z=mark(skua())
 assert z.count('{')==z.count('}')
 (b/'moraine.cpp').write_text(z)
