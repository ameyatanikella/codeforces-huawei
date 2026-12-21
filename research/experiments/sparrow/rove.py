"""Divert a repeated outgoing choice into a new possible incoming arc.
Test the side of the cut, the proposal type, and the source of the offer."""
from tidal import change,kagu,sys,os,squeeze
from smallband import medium_gate
options=dict(swamphen=131,fieldwren=1,pipile=35)
def route(name):
 return medium_gate(change(kagu(),options[name]))
if __name__=='__main__':
 for name in sys.argv[1:]:
  z=route(name)
  assert z.count('{')==z.count('}') and 'tidal.seen' not in z and 'envs("MODE"'not in z
  print(name,len(z),options[name])
  if 'inspect'not in os.environ:squeeze(name,z,570,67500)
