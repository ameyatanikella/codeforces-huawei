from common import *
from calibrate23 import calibrate_source
if __name__=='__main__':
 calibrate_source('26')
 for script in ['splitfreeze','prescreen']:
  log=j/(script+'_b.log')
  if not log.exists():
   with log.open('x')as out:
    ret=sp.run([sys.executable,'-u',k/(script+'.py')],stdout=out,stderr=sp.STDOUT)
    print(script,ret.returncode)
