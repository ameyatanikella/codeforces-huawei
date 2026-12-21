from quarry import *
import sys,os
def thrush():return approach(dunlin(),1)
def jay():return approach(dunlin(),2|2048)
def bittern():return approach(dunlin(),4|8|256|128)
if __name__=='__main__':
 for nm in sys.argv[1:]:
  z=globals()[nm]()
  assert 'quarry.show'not in z and 'envs("MODE"'not in z
  print(nm,len(z),flush=True)
  if 'inspect'not in os.environ:squeeze(nm,z,565,67400)
