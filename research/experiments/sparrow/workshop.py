"""Release selected solvers with a common compile, score and paired check."""
from airfoil import *
import subprocess as sp,os,sys
def release(batch,level=603,goal=66700):
 assert 1<=len(batch)<=3
 for k,z in batch.items():
  assert k.isalnum()
  assert all(check not in z for check in ('envs("MODE"','getenv("MODE")','fprintf(stderr','abort();'))
  assert z.count('{')==z.count('}') and 'int main(){'in z
  assert not (b/(k+'.cpp')).exists()and not (b/(k+'_min.cpp')).exists()
  squeeze(k,z,level,goal)
  h=(b/(k+'_min.cpp')).read_bytes()
  assert len(h)+h.count(b'\n')<=65536
 check=sp.check_call
 check(['bash',d/'compile.sh',*[v for k in batch for v in (k,k+'_min')]])
 check([sys.executable,d/'lexcmp.py',*batch])
 for k in batch:
  check([sys.executable,d/'check.py',k])
  check([sys.executable,d/'resident.py',k])
def trial(tag,folder,which,arms,tl,seed):
 controls='dunlin_min dunlin_min:r kagu_min kagu_min:r v36d v38_original v38_original:r'.split()
 assert len(set(arms+controls))==len(arms+controls)
 sp.check_call([sys.executable,d/'bench.py',tag,'@'+str(b/folder),str(which),str(tl),*controls,*arms],env=dict(os.environ,SEED=str(seed),BASE='dunlin_min'))
def summary(tags):
 s=sp.check_output([sys.executable,d/'both.py',*tags],text=True)
 with (d/(tags[-1]+'Both.txt')).open('x')as f:f.write(s)
 print(s,flush=True)
