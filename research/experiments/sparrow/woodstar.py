from confluence import *
def woodstar():return combine(kagu(),1)
def triller():return combine(kagu(),10)
def broadbill():return combine(kagu(),139)
if __name__=='__main__':
 for name in sys.argv[1:]:
  z=globals()[name]()
  assert z.count('{')==z.count('}')and 'getenv("MODE")'not in z and 'cfChecks'not in z
  print(name,len(z),flush=True)
  if 'inspect'not in os.environ:squeeze(name,z,565,67400)
