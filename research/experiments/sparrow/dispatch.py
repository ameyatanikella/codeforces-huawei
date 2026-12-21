from vireo import *
def queue(z):
 def sub(a,b):
  nonlocal z
  assert z.count(a)==1,a
  z=z.replace(a,b)
 sub('struct Filter{',(d/'dispatch.inc').read_text()+'\nstruct Filter{\n double score=0,large=0,medium=0;bool usual=false;')
 sub('  bool accept=key>=boundary;', '  score=key;large=h;medium=g;usual=key>=boundary;bool accept=usual;')
 sub('(.56*(.45+frac))*paid','(dispatch.rate*(.45+frac))*paid')
 sub('  return accept;\n }\n} filter0;', '  return accept||key>=boundary-dispatch.margin;\n }\n} filter0;')
 sub(' relief.init();double adjustAt=', ' dispatch.init();relief.init();double adjustAt=')
 sub('   double frac=(t-start)*invDur;fraction=frac;', '   dispatch.clear();double frac=(t-start)*invDur;fraction=frac;')
 sub('    if(filter0.select(s,m,d,coin,fraction,invT,price,bump,d+grant>bump)&&precedenceBlock(s,m)){','''    double room0=d+coin;
    if(filter0.select(s,m,d,coin,fraction,invT,price,bump,d+grant>bump)
       &&dispatch.add(s,m,room0,bump,filter0.score,filter0.large,filter0.medium,filter0.usual,fraction,accepted,iters)){''')
 sub('if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){','if(chainStep(s,win,m,room0,price,pressure,prevDepth)){++dispatch.won;')
 sub('purse.reset();closeWindows();','dispatch.show(iters,accepted);purse.reset();closeWindows();')
 return z
if __name__=='__main__':(b/'dispatch.cpp').write_text(queue(vireo()))
