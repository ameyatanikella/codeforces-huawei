from loon import *
def alder(z):
 def sub(a,b):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a))
  z=z.replace(a,b)
 sub('static bool retried;', (d/'alder.inc').read_text()+'\nstatic bool retried;')
 sub(' if(depth==prevDepth)retried=false;', ' if(depth==prevDepth){retried=false;alder.begin();}')
 sub('   Reply::Trial way=reply.record(s,more,g);','''    if(backup.b&&!retried)alder.nominate(s,w,more,backup,best,second,credit,depth);
    Reply::Trial way=reply.record(s,more,g);''')
 sub('   if(backup.b&&!retried){', '   if(backup.b&&!retried&&alder.use(depth)){')
 sub('if(chainStep(s,w,backup,credit,price,pressure,depth-1)){reply.write(way);return true;}', 'if(chainStep(s,w,backup,credit,price,pressure,depth-1)){alder.paid();reply.write(way);return true;}')
 sub(' const double curve=0.11,',' alder.init();\n const double curve=0.11,')
 sub('fraction=frac;', 'fraction=frac;alder.late=frac;')
 sub('purse.reset();closeWindows();','alder.show(iters,accepted);purse.reset();closeWindows();')
 return z
if __name__=='__main__':
 z=alder(dunlin())
 assert z.count('{')==z.count('}')
 (b/'alder.cpp').write_text(z)
