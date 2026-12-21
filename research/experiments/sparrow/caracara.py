"""Score each alternate once during descent. Only the single best
level gets to retry. The route is already restored on unwinding."""
from kagu import *
from alder import alder
def nominate(z,coef,gate=False):
 z=alder(z)
 i=z.index('struct Alder{')
 j=z.index('} alder;',i)
 k=z.index(' void nominate(const State&',i)
 p=z.index('  int common=0',k)
 q=z.index('  ++found;n++;',p)
 lines=z[p:q]+z[z.index('  auto id=memo.mark(s,b);',q):z.index('  cached+=hit;',q)]
 z=z[:i]+'''struct Alder{
 int keep=-1;
 double late=0,high=0;
 void begin(){high=-1.e30;keep=-1;}
'''+z[k:z.index('  if(!mode)return;',k)]+lines+'''  double gap=(second-PARAM*primary)/scal;
  double merit=gap-.066*(edges+.25*(common-1))-(hit?1.8:0.);
  if(merit>=high)high=merit,keep=depth;
 }
 bool use(int depth){
  return keep==depthGATE;
 }
'''.replace('PARAM',str(coef)).replace('GATE','&&high>=(.08-.26*late)'if gate else'')+z[j:]
 for t in ['alder.init();','alder.paid();','alder.show(iters,accepted);']:assert z.count(t)==1;z=z.replace(t,'')
 if not gate:z=z.replace('alder.late=frac;','')
 return z
def caracara():return nominate(kagu(),.68)
def parula():return nominate(kagu(),0.)
def silvereye():return nominate(kagu(),1.,True)
if __name__=='__main__':
 for name in sys.argv[1:]:
  z=globals()[name]();assert z.count('{')==z.count('}')and 'getenv("MODE")'not in z
  print(name,len(z),flush=True)
  if 'inspect'not in os.environ:squeeze(name,z,565,67400)
