"""Three independently checked releases from the locked omission experiment."""
from meridian import *
from tidal import change
def targeted(name):
 selected={n:'high' if move else 'low'for n,move in axes.items() if n not in {'rescue','credit','relief'}}
 assert len(selected)==5
 z=design(kagu(),selected)
 if name=='galah':z=change(z,131)
 elif name=='budgie':z=align(z,62)
 else:assert name=='cockatoo'
 return medium_gate(z)
if __name__=='__main__':
 for n in sys.argv[1:]:
  z=targeted(n)
  assert z.count('{')==z.count('}')and 'envs("MODE"'not in z and 'tidal.seen'not in z and 'tlMode'not in z
  print(n,len(z))
  if 'inspect'not in os.environ:squeeze(n,z,570,67500)
