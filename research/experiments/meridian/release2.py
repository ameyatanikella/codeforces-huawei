from publish import *
sys.path.insert(0,str(D.resolve()))
from direct import direct
from prepare_north import lean
from north import source,corrected
def directed(z,m):
 apex='static int retried;' in z
 if apex:z=replace(z,'static int retried;','static bool retried;')
 z=direct(z,m)
 if apex:z=replace(z,'static bool retried;','static int retried;')
 z=replace(z,'static int directMode,directEvery;',f'static constexpr int directMode={m},directEvery={32 if m&1 else 256 if m&2 else 96};')
 z=section(z,' directMode='+str(m)+';directEvery=', ' bool soft=', '')
 return z
def program(name):
 if name in ('mr26','mr27','mr28','mr29'):
  return trim(directed(kagu(),dict(mr26=0,mr27=9,mr28=512,mr29=2)[name]))
 if name in ('mr30','mr31','mr32'):
  return trim(lean(directed(corrected(source(),1),dict(mr30=0,mr31=9,mr32=512)[name])))
 if name in ('mr33','mr34','mr35'):
  from twins import twins
  m=dict(mr33=64,mr34=129,mr35=0)[name]
  return trim(lean(twins(corrected(source(),1),m)))
 raise ValueError(name)
if __name__=='__main__':
 for name in sys.argv[1:]:
  z=program(name)
  if os.getenv('DRY'):print(name,len(z))
  elif os.getenv('TRY'):compact(name,z,False)
  else:compact(name,z)
