from outer import *
from release5 import *
from hashlib import sha256
def fix(m):
 assert sha256(Path('research/sources/former_names/solver_apexr7.cpp').read_bytes()).hexdigest()=='e901a7ef6c13eb0a7e7221ea11315dcb5cdde04f13b4930cfadd1b25a7f55d1b'
 z=r7(m)
 # Only normal-size caches in these experiments.
 z,count=re.subn(r'#if(?:def MICRO_CACHE| defined\(ULTRA_CACHE\)\|\|defined\(MICRO_CACHE\))\n.*?#else\n(.*?)#endif\n',r'\1',z,flags=re.S)
 assert count==8,count
 z=section(z,'static int L_MODE,','struct SixJ{',f'''static constexpr int L_MODE={m&3},L_FIRST={m&4},L_T1={m&8},F_MODE={1 if m&16 else 32 if m&32 else 0};
static constexpr double E_FADE={'.11'if m&64 else '.058'if m&128 else '.075'};
''')
 z=replace(z,' load5();','')
 if not m&48:
  z=section(z,'struct LocationField{','struct Reply{','')
  z=section(z,'     if(location.active){', '    }\n    else{relief.strength', '')
  for x in ['static inline double spotlight(int u,int v);','  value-=spotlight(u,v)*r;','if(location.active)swap(location.harm[i*MAT_S+j],location.harm[j*MAT_S+i]);',' location.init(F_MODE);']:
   z=replace(z,x,'')
  assert 'location.' not in z
 z=section(z,' if(E_PIV==1)', ' for(;;iters++){','')
 z=section(z,'    if(E_PREFR&&!net.n', '    if(!net.n&&frac>=net.next)', '')
 return z
def issue10(n,z,write=True):
 a=inspect.getsource(compact).replace('duration_cast duration','wpRunSimd duration_cast duration').replace('587,67250','650,63000')
 scope=dict(compact.__globals__)
 exec(a,scope)
 scope['compact'](n,z,write)
modes={'mr120':5,'mr121':0,'mr122':21,'mr123':69,'mr124':133,'mr125':6,'mr126':13}
if __name__=='__main__':
 for arg in sys.argv[1:]:
  z=fix(modes[arg])
  print(arg,len(z),flush=True)
  if not os.getenv('DRY'):issue10(arg,z,not os.getenv('DRYRUN'))
