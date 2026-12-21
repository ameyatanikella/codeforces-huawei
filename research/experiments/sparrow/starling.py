"""Three ways of using exact unrestricted contraction losses.
Starling adds a unit of charge to the existing static list heuristic.
Dipper changes only the list of links sampled for replacement.
Robin actually prices the temporary arc during the early search."""
from bond import *
def starling():return join(dunlin(),2)
def dipper():return join(dunlin(),64|4)
def robin():return join(dunlin(),1024|1)
if __name__=='__main__':
 for name in sys.argv[1:]:
  z=globals()[name]()
  assert z.count('{')==z.count('}')and 'getenv("MODE")'not in z and 'bond.show'not in z
  print(name,len(z),flush=True)
  if 'inspect'not in os.environ:squeeze(name,z,565,67400)
