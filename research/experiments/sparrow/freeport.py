from aim import *
def port(z):
 z=z.replace('static void anneal(', (d/'freeport.inc').read_text()+'\nstatic void anneal(')
 z=z.replace(' const double curve=0.11,',' freeport.init();RNG fpr(rng.s^13845353248ULL);\n const double curve=0.11,')
 z=z.replace('   if(soft&&frac>=archStart', '''   if(soft&&freeport.every&&!(iters&(freeport.every-1))&&frac>(freeport.mode&1048576?.54:.14)&&frac<.966){
    double t0=elapsed();
    accepted+=freeport.move(s,win,fpr,price,invT,pressure);freeport.spent+=elapsed()-t0;
   }
   if(soft&&frac>=archStart''')
 z=z.replace('purse.reset();closeWindows();','freeport.show();purse.reset();closeWindows();')
 assert 'freeport.move' in z and 'freeport.show' in z
 return z
if __name__=='__main__':(b/'freeport.cpp').write_text(port(direct(linnet(),7)))
