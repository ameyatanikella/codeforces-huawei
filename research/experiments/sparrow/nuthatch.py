from stow import *
import sys,os
# Compare one late call before the band scan with interleaving during the
# search, and with spending the last short gap on the larger neighborhood.
def nuthatch():return buffer(dunlin(),0)
def skylark():return buffer(dunlin(),128|256|1|512)
def auklet():return buffer(dunlin(),128|4096|2|2048)
if __name__=='__main__':
 for nm in sys.argv[1:]:
  z=globals()[nm]()
  assert 'stow.show'not in z and 'envs("MODE"'not in z
  print(nm,len(z),flush=True)
  if 'inspect'not in os.environ:squeeze(nm,z,565,67400)
