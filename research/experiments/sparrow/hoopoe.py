"""Directed ejection moves with a completed path required at each commit."""
from hinge import *
import re
def detach(z,m):
 assert m>0 and m<16777216
 z=hinges(z);i=z.index('struct Hinge{');j=z.index('} hinge;',i)
 src=z[i:j];src=src[:src.index('  void audit()')]+src[src.index(' };\n RNG rnd'):]
 src=src[:src.index(' int mode=')]+''' int bestDepth=0;
 double spent=0,unit=0,T=0,price=0,fee=0,record=0,coin=0;
 int result[505];
'''+src[src.index(' int a(const State&'):]
 src=src[:src.index(' void show(long')]
 src=src[:src.index('  if(audit){')]+src[src.index('  double total=merit'):]
 src=src.replace('if(!audit&&(','if((').replace('if(audit)test.audit();','').replace('if(audit)base.audit();','')
 for k in 'closing connected priced admitted extensions calls ori'.split():src=src.replace('++'+k+';','')
 src=src.replace('++changed;deep+=bestDepth>3;good+=record>coin;','')
 src=src.replace('if(d+len>N)abort();','if(d+len>N)return;')
 src=src.replace('if(!mode||frac<start','if(frac<start')
 src=src.replace('if(!(mode&65536))',''if not m&65536 else 'if(false)')
 src=src.replace('(mode&32768)','true' if m&32768 else'false')
 src=src.replace('  if((mode&131072)&&u!=v)return;', '  if(u!=v)return;' if m&131072 else'')
 src=src.replace('int more=(mode&262144)?0:(mode&524288)?6:2;', 'int more='+str(0 if m&262144 else 6 if m&524288 else 2)+';')
 assert m&1048576==0 and m&2097152==0
 src=src.replace('(mode&1048576)||','').replace('!(mode&1048576)&&','').replace('!(mode&2097152)&&','')
 src=src.replace('mode&4194304?0.:','')
 data=dict(width=3 if m&16 else 10 if m&32 else 6,depth=3 if m&4 else 12 if m&8 else 7,credit=.0 if m&8192 else .99 if m&16384 else .73,noise=.0 if m&2048 else .2 if m&4096 else .067,start=.424 if m&64 else .75 if m&128 else .093,stop=.704 if m&256 else .966,limit='due*'+str(.158 if m&512 else .026 if m&1024 else .068))
 # Avoid template deduction conflicts in min calls, and keep integral widths.
 for name,value in data.items():src=re.sub(r'\b'+name+r'\b',str(value),src)
 assert 'mode'not in src and 'audit'not in src
 z=z[:i]+src+z[j:]
 z=z.replace('hinge.show(iters,accepted);','').replace(' hinge.init(deadline);','')
 z=z.replace('hinge.period-1',str(1023 if m&1 else 8191 if m&2 else 4095))
 assert z.count('{')==z.count('}')
 return z
def hoopoe():return detach(dunlin(),1)
def grouse():return detach(dunlin(),1|16|8|32768)
def tanager():return detach(dunlin(),1|64|512|16)
if __name__=='__main__':
 for name in sys.argv[1:]:
  z=globals()[name]()
  print(name,len(z),flush=True)
  if 'inspect'not in os.environ:squeeze(name,z,604,67180)
