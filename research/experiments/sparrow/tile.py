from vireo import *
from build import probe
def tile_live(z):
 code=(d/'tile.inc').read_text()
 z=z.replace('static void anneal(',code+'\nstatic void anneal(')
 z=z.replace(' const double curve=0.11,',' tile.init(deadline);\n const double curve=0.11,')
 z=z.replace('   if(soft&&frac>=archStart', '''   if(soft&&!(iters&(tile.period-1))&&tile.attempt(s,win,frac,deadline,price,pressure,1./invT))++accepted;
   if(soft&&frac>=archStart''')
 z=z.replace('purse.reset();closeWindows();','tile.report(iters,accepted);purse.reset();closeWindows();')
 for key in ['tile.attempt','tile.report','tile.init(']:assert z.count(key)==1,key
 return z
if __name__=='__main__':
 z=tile_live(vireo())
 (b/'tile.cpp').write_text(z)
 z=probe(z,'','tile.init(TL);tile.audit(cur,rng);')
 assert 'tile.audit(cur,rng)'in z
 (b/'tileTest.cpp').write_text(z)
