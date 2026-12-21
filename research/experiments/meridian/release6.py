from channel import *
from moor import moor
def program(name):
 f,n,m={
 'mr65':(compass,0,0),'mr66':(channel,0,0),'mr67':(channel,0,16),'mr68':(channel,1,0),'mr69':(compass,1,0),
 'mr70':(moor,0,0),'mr71':(moor,0,66),'mr72':(moor,1,0),'mr73':(channel,1,16),'mr74':(compass,0,2),'mr75':(channel,0,32)
 }[name]
 z=f(rank(corrected(source(),1),128) if n else baseline(),m)
 if f==channel:
  z=replace(z,' int mode=0;',f' static constexpr int mode={m};') if z.count(' int mode=0;')==1 else replace(z,' int mode=0;\n double ratio=.63',f' static constexpr int mode={m};\n double ratio=.63')
  z=replace(z,'  mode=k;ratio=mode&1?.35:mode&2?.91:.646;', '  ratio=.646;')
  if m==16:
   z=section(z,'static void inward(', 'static int layers;', '')
   z=replace(z,'    if(!(channel.mode&16))inward(s);','')
 if f==moor:
  z=replace(z,' int code=0;\n bool place',f' static constexpr int code={m};\n bool place')
  z=replace(z,' moor.code='+str(m)+';','')
 if n:z=strip_unused(lean(z))
 return trim(z)
if __name__=='__main__':
 for x in sys.argv[1:]:
  a=program(x)
  print(x,len(a))
  if os.getenv('DRY'):continue
  export(x,a,not os.getenv('DRYRUN'))
  if os.getenv('CPU'):
   from cpu import published
   cpumany(published([x]))
