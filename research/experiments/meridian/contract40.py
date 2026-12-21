from beacon import route
from build import *
from crossing import audit
from cpu import cpu
def contract(z,m=None):
 a=(D/'contraction.inc').read_text()
 if m is not None:a=replace(a,' int mode=0;',f' static constexpr int mode={m};')
 z=replace(z,'static void edgePrices(',a+'\nstatic void edgePrices(')
 if m is None:z=replace(z,' propagateWindows();',' contractCost.mode=atoi(envs("TRIAL","0"));propagateWindows();')
 z=replace(z,'toll=.15;slotPrices();edgePrices(1.0/QG_EST);','toll=.15;slotPrices();contractCost.run();edgePrices(1.0/QG_EST);')
 z=replace(z,'   return res[u]+bid[v]-(e&524287)*slope+(e>>19)*.000002;',
 '''   double fee=min(unit,max(0.,tax[u][v]));
   return res[u]+bid[v]-(e&524287)*slope+(e>>19)*.000002+(contractCost.mode&256?.2*fee:0.);''')
 z=replace(z,'  double z=(e&524287)*.001*s.invQG-.002*((e>>19)*.001)-res[x]-bid[y];','''  double z=(e&524287)*.001*s.invQG-.002*((e>>19)*.001)-res[x]-bid[y];
  if(contractCost.mode&512)z-=.19*min(scal,tax[x][y]);''')
 return z
if __name__=='__main__':
 a=contract(route())
 b=contract(kagu().replace('limitR=.50;','limitR=.34;'))
 c=audit(replace(a,'struct Filter{','static int debt=0;\nstruct Filter{'))
 print(len(a),len(b))
 if 'build'in sys.argv:many({'cpu_contract':cpu(a),'cpu_bill':cpu(b),'contractAud':c})
