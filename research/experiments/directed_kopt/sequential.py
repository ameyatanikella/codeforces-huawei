"""Serialize timed panels with compilations, keeping the complete logs."""
from common import *
def run(names):
 for name in names.split():
  script,_,tag=name.partition(':')
  log=j/((tag or script)+'.log')
  if not (k/(script+'.py')).exists() or log.exists():continue
  with log.open('x')as fp:
   r=sp.run([sys.executable,'-u',k/(script+'.py')],stdout=fp,stderr=sp.STDOUT)
   print('completed',name,r.returncode,flush=True)
