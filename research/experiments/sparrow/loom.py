# Restored from the original standalone move, Swift and its run b11.
from swift import *
def loom(z):
 z=z.replace('static Trellis net;', 'static Trellis net;\n'+(d/'loom.inc').read_text())
 z=z.replace(' const double curve=0.11',' loom.init();\n const double curve=0.11')
 z=z.replace('   if(soft&&frac>=archStart','''   if(soft&&frac>=.31&&frac<.967&&!(iters&(loom.step-1)))
    accepted+=loom.move(s,win,rng,invT,price,pressure);
   if(soft&&frac>=archStart''')
 return z
if __name__=='__main__':(b/'loom.cpp').write_text(loom(swift(rook())))
