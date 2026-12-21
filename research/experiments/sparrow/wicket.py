from shrike import *
def wicket(z):
 z=z.replace('struct Purse{',(d/'wicket.inc').read_text()+'\nstruct Purse{')
 z=z.replace(' const double curve=0.11,',' wicket.init();\n const double curve=0.11,')
 z=z.replace('   if(soft&&frac>=archStart', '''   if(soft&&!(iters&(wicket.every-1)))
    accepted+=wicket.seek(s,win,rng,invT,price,pressure,frac);
   if(soft&&frac>=archStart''')
 z=z.replace(' purse.reset();closeWindows();',' wicket.show();purse.reset();closeWindows();')
 assert 'wicket.seek' in z and 'wicket.show' in z
 return z
if __name__=='__main__':(b/'wicket.cpp').write_text(wicket(efficient(hawk())))
