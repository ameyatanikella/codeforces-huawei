from focus import *
def spring(z):
 # Search for a repairable open edge, even when none of the sampled
 # cut positions passes the immediate acceptance gate.
 z=change(z,' int kept=-1;\n for(int t=0;t<multiK;t++){',''' int kept=-1;
 bool probe=(a&15)==5;
 double lower=-.00032-.00018*(10000*s.invQG);
 for(int t=0;t<multiK;t++){''')
 z=change(z,'  b>>=12;\n }\n if(kept<0)return false;', '''  if(probe&&z>lower){
   lower=z;carry=coin;kept=w;m.dGi=dg;m.dEi=dr;
  }
  b>>=12;
 }
 if(kept<0)return false;''')
 return z
def weave(z):
 # Transfer search width from distant to nearby arcs when windows bind.
 z=change(z,'   int i=g,j=g;\n   if(z<limit)', '''   int i=g,j=g;
   if(z<limit)''')
 z=change(z,'   int gap=len;\n   if(++z0==span)', '''   int gap=len;
   if(gap==2){
    int p=coalBwd[s.p[i-1]],q=coalFwd[s.p[j]];
    gap=min(8,max(2,(p+q+1)/2));
   }
   if(++z0==span)''')
 return z
if __name__=='__main__':
 for name in sys.argv[1:]:
  method,_,label=name.partition(':')
  z=base()
  for k in method.split('_'):z=globals()[k](z)
  build(label or method,z,bool(label))
