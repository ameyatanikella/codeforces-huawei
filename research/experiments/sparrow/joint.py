from shrike import *
def joint(z):
 z=z.replace('static void alternatives(const State&s){',(d/'joint.inc').read_text()+'\nstatic void alternatives(const State&s){')
 z=z.replace('toll=.15;slotPrices();edgePrices(1.0/QG_EST);','toll=.15;slotPrices();edgePrices(1.0/QG_EST);joint.build();')
 z=z.replace(' rent=.05;', ' rent=joint.fee;')
 z=z.replace('  if(z<low)g=k,low=z;', '''  z-=joint.adjust(x,y,0.,scal);
  if(z<low)g=k,low=z;''')
 z=z.replace('     double q=res[x]+bid[y];','     double q=joint.adjust(x,y,res[x]+bid[y],scal);')
 assert 'joint.build' in z and z.count('joint.adjust')==2 and 'rent=joint.fee' in z
 return z
if __name__=='__main__':(b/'joint.cpp').write_text(joint(efficient(hawk())))
