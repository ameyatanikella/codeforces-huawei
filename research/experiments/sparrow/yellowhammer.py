from kagu import *
from canopy import canopy
def portfolio(z,policy):
 z=canopy(z)
 def cut(a,b,r=''):
  nonlocal z
  i=z.index(a);z=z[:i]+r+z[z.index(b,i):]
 cut(' int mode=0,age=0,n=0',' double charge(double pressure)',f''' static constexpr int mode={policy};
 int age=0,peakPenalty=0;
 double change[18]={{}};
 void init(){{
  for(int i=1;i<=17;i++)change[i]=(mode&8?-1.:1.)/i;
 }}
''')
 cut('   if(c[16]&&hist','  double amplitude=', '''   for(int h:c)hist[h]=0;
  }
''')
 cut('  double amplitude=','  double base=grade', '''  double amplitude=.031,expiry=.024;
''')
 cut('  int stride=mode&2097152','  recent.slot=slot;', '''  if(h&&age%2)slot=(age-age/2-1)%h;
  if(slot==16)return false;
''')
 cut(' void show(long it,long ac){\n  double q=1./max(1,n);','} canopy;')
 cut('   oldP=canopy.mode','   if(soft&&frac>=reflect')
 for a in ['canopy.show(iters,accepted);','++kept;',',pairs=0,full=0',',fresh=0,distinct=0','  n++;\n  member[16]','   if(j!=16)meanAge+=a;',',meanAge=0']:
  assert z.count(a)==1,a;z=z.replace(a,'  member[16]'if 'member' in a else '')
 return z
def yellowhammer():return portfolio(kagu(),0)
def monal():return portfolio(kagu(),8)
def flicker():return portfolio(kagu(),65536+64+16+262144)
if __name__=='__main__':
 for name in sys.argv[1:]:
  z=globals()[name]();assert z.count('{')==z.count('}')and 'getenv("MODE")'not in z
  print(name,len(z),flush=True)
  if 'inspect'not in os.environ:squeeze(name,z,565,67400)
