from cove import *
def dovekie():return charge(kagu(),0)
def grackle():return charge(kagu(),32|64|1024)
def warbler():return charge(kagu(),1|64)
if __name__=='__main__':
 for name in sys.argv[1:]:
  z=globals()[name]()
  assert 'envs("MODE"'not in z and 'cove.check'not in z and 'cove.update' in z
  print(name,len(z),flush=True)
  if 'inspect'not in os.environ:squeeze(name,z,565,67400)
