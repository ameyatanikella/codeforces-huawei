from kestrel import *
def test(z):
 z=z.replace('struct Purse{',(d/'fiscal.inc').read_text()+'\nstruct Purse{')
 z=z.replace(' const double curve=0.11,',' fiscal.init();\n const double curve=0.11,')
 z=z.replace('    if(mainPass)price=1.0+initprice*extra*max(0.0,1.0-frac/pEnd);','''    if(mainPass){
     if(!(iters&2047))price=fiscal.price(s,frac,scale,1.0+initprice*extra*max(0.0,1.0-frac/pEnd),extra);
    }''')
 assert 'fiscal.price(s' in z
 return z
if __name__=='__main__':(b/'fiscal.cpp').write_text(test(kestrel()))
