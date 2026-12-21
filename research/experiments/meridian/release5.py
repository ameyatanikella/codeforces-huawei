from release3 import *
from field import field
from cascade import cascade
import inspect
def strip_unused(z):
 # North never emits a two-block exchange. Check this at the point of
 # specialization so any future operator cannot silently lose support.
 assert not re.search(r'\.type\s*=\s*2\b',z)
 assert not re.search(r'\bMove\s+\w+\s*\{\s*2\s*,',z)
 z=section(z,'static inline bool fourPrec(', 'static inline bool feasibleMove(', '')
 for old in ['m.type==2?fourFeas(s,m):','if(m.type==2)fourApply(s,m);else ','m.type==2?fourPrec(s,m):']:z=replace(z,old,'')
 z=section(z,'  if(m.type==2){','  if(m.type){','')
 return z
def standardfield(z,m=0):
 z=field(z,m)
 z=section(z,' int mode=0,rounds=2;',' void fit(const State&s,double frac){',f''' static constexpr int mode={m},rounds=2;
 static constexpr double factor=.50,pay={'.057'if not m&32 else '0.'};
 double next=.14;
''')
 assert m in (0,32)
 z=replace(z,' location.init('+str(m)+');','')
 z=replace(z,'(mode&128?.225:.127)','.127')
 z=replace(z,'mode&256?.38:1.33','1.33')
 z=replace(z,'mode&512?.0:.24','.24')
 z=replace(z,'  if(mode&1024)slope=-slope;','')
 z=replace(z,'if(!(location.mode&2048)){','{')
 z=replace(z,'location.mode&4096?0.:','')
 if m&32:
  z=section(z,' void shade(double frac){','} location;', '')
  z=replace(z,'     location.shade(frac);','')
 return z
def program(name):
 n,r,kind,m={
   'mr58':(1,None,0,0),'mr59':(1,128,0,0),'mr60':(1,128,0,32),'mr61':(1,8,0,0),
   'mr62':(1,128,1,256),'mr63':(1,128,1,2048),'mr64':(1,128,1,257)
 }[name]
 z=corrected(source(),1)if n else kagu()
 if r!=None:z=rank(z,r)
 z=cascade(z,m) if kind else standardfield(z,m)
 if n:z=strip_unused(lean(z))
 return trim(z)
def export(name,z,write=True):
 # Retain the existing reversible tokenizer, allowing it to continue
 # through less common repeated sequences when space is tight.
 scope=dict(compact.__globals__)
 exec(inspect.getsource(compact).replace('587,67250','610,63150'),scope)
 scope['compact'](name,z,write)
if __name__=='__main__':
 for name in sys.argv[1:]:
  z=program(name)
  print(name,len(z))
  if os.getenv('DRY'):continue
  export(name,z,not os.getenv('TRY'))
  if os.getenv('CPU'):
   from cpu import cpumany,published
   cpumany(published([name]))
