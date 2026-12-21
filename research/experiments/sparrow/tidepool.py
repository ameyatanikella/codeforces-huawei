"""Damp the exploration goal during expensive intervals, raise it during
cheap intervals or set an absolute time-per-job reference."""
from cadence import *
options=dict(sunbeam=2,thrasher=6,catbird=17)
def apply(name):
 z=medium_gate(test(gallinule(),options[name]))
 assert z.count('{')==z.count('}') and 'cadence.bins' not in z and 'envs("MODE"'not in z
 return z
if __name__=='__main__':
 for name in sys.argv[1:]:
  z=apply(name);print(name,len(z),options[name])
  if 'inspect'not in os.environ:squeeze(name,z,571,67400)
