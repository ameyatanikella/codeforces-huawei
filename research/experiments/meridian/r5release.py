"""Reproduce the actual r5ejuc build. Make the compile-time selection explicit."""
from release10 import issue10
from build import *
from hashlib import sha256
from same48 import verify
import re
def selection():
 p=Path('research/sources/former_names/solver_apexr5_ej.cpp')
 assert sha256(p.read_bytes()).hexdigest()=='c57b447d36fb3f8817cb365b96138ece755ca3b81bbcb3ee33f27143d9f3e1d4'
 z,n=re.subn(r'#ifdef ULTRA_CACHE\n(.*?)#else\n.*?#endif\n',r'\1',p.read_text(),flags=re.S)
 assert n==8
 return z
def preset():
 z=selection()
 # Freeze all original environment defaults. Remove dead experiment controls.
 z=section(z,'static int E_NET=', 'struct SixJ{','static double _INV_SCAL=1.0;\n')
 z=replace(z,' load5();','')
 z=section(z,' if(E_PIV==1)', ' for(;;iters++){','')
 z=section(z,'    if(E_PREFR&&!net.n', '    if(!net.n&&frac>=net.next)', '')
 z=section(z,'   else if(E_NET==2||E_NET==3)', '\n','')
 z=section(z,' if(E_BESTK&&peakFeas', '\n','')
 z=section(z,'  if(E_NETCAP>0)', '\n','')
 z=section(z,'    int _off=(E_NET==1||E_NET==3)', '\n','    int _off=max(0,net.n-960);')
 z=section(z,' nextK=E_CSK==1?', 'origin=.039;', ' nextK=30;stepK=5;')
 for old,new in [('E_DP?E_DP:4','4'),('E_NOREP||',''),('(E_EP>=2?10:6)','6'),('(gap==2||(E_EP==3&&gap==1))','gap==2'),('E_EP?40:14','14'),('E_FADE','0.075'),('E_T0','0.38'),('E_TEND','0.055'),('(E_SH?E_SH:6)','6'),('E_REF==1?2.0:.385','.385'),('(E_CUT?E_CUT*0.01:.82)','.82')]:z=replace(z,old,new)
 assert not re.search(r'\bE_[A-Z0-9]+',z)
 return z
if __name__=='__main__':
 z=preset()
 print(len(z),flush=True)
 if 'build'in sys.argv:
  issue10('apexr5ejuc',z,not os.getenv('DRYRUN'))
 if 'match'in sys.argv:
  p=B/'cpu_r5selection.cpp'
  assert not p.exists()or p.read_text()==selection()
  if not p.exists():p.write_text(selection())
  verify('apexr5ejuc,r5selection,0')
