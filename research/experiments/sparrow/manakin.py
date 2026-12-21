"""A precedence-blocked opening and its joint repair. Two baselines
and complementary lengths of the continuation after restoring legality."""
from barrier import *
def manakin():return bypass(kagu(),260)
def lorikeet():return bypass(kagu(),132)
def jacamar():return bypass(dunlin(),388)
if __name__=='__main__':
 for nm in sys.argv[1:]:
  z=globals()[nm]()
  assert z.count('{')==z.count('}') and 'envs("MODE"' not in z and 'barrier.show'not in z
  assert 'doubleMove(true)'in z and 'doubleMove(false)'in z and '++landed' not in z
  print(nm,len(z),flush=True)
  if 'inspect'not in os.environ:squeeze(nm,z,565,67400)
