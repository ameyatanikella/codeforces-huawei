from shrike import *
def cirrus(z):
 z=z.replace('struct Purse{',(d/'cirrus.inc').read_text()+'\nstruct Purse{')
 z=z.replace(' const double curve=0.11,',' cirrus.init();\n const double curve=0.11,')
 z=z.replace('   if(soft&&frac>=archStart', '''   if(soft&&!(iters&(cirrus.every-1)))
    accepted+=cirrus.move(s,win,rng,frac,price,pressure,invT);
   if(soft&&frac>=archStart''')
 z=z.replace(' purse.reset();closeWindows();',' cirrus.show();purse.reset();closeWindows();')
 assert 'cirrus.move' in z and 'cirrus.show' in z and 'w.run(a,b-1,k-a,diff,refuse)' in z
 return z
if __name__=='__main__':(b/'cirrus.cpp').write_text(cirrus(efficient(hawk())))
