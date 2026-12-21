"""Allow some agents to move more often than others. Combine two
directions when the drift of the entry matches that of the exit."""
from kagu import *
from hazel import hazel
def mobile(z,mode):
 z=hazel(z)
 def cut(a,b,r=''):
  nonlocal z
  i=z.index(a);z=z[:i]+r+z[z.index(b,i):]
 cut(' int mode=0,first[2]',' double step=',f' static constexpr int mode={mode};\n int first[2];\n')
 cut(' double expected[4]',' void init(const State&s)')
 cut('  mode=atoi(envs("MODE","0"));','  step=mode&1?')
 cut('  if(mode&256){','  double w=weight;')
 cut('  if((mode&65536)','  aim=clamp(')
 cut('  double*r=expected','  return aim;')
 cut(' void show(long it,long ac){\n  fprintf(stderr,"hazel','} hazel;')
 for a in ['++rounds;','hazel.show(iters,accepted);','conc+=table[j]*table[j];dom+=v;',',dom=0,conc=0']:assert a in z;z=z.replace(a,'')
 return z
def cormorant():return mobile(kagu(),0)
def ouzel():return mobile(kagu(),128|4)
def skylark():return mobile(kagu(),16)
if __name__=='__main__':
 for name in sys.argv[1:]:
  z=globals()[name]();assert z.count('{')==z.count('}')and 'getenv("MODE")'not in z
  print(name,len(z),flush=True)
  if 'inspect'not in os.environ:squeeze(name,z,565,67400)
