from grove import *
def shama():return cycle(kagu(),1)
def tattler():return cycle(kagu(),9)
def crake():return cycle(kagu(),129)
if __name__=='__main__':
 for name in sys.argv[1:]:
  z=globals()[name]()
  assert z.count('{')==z.count('}')and 'envs("MODE"'not in z and 'grove.shifts'not in z
  print(name,len(z),flush=True)
  if 'inspect'not in os.environ:squeeze(name,z,565,67400)
