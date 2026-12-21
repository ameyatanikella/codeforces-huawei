from equinox import *
def shelduck():return equip(kagu(),1)
def bufflehead():return equip(kagu(),4608)
def phalarope():return equip(kagu(),12288)
if __name__=='__main__':
 for name in sys.argv[1:]:
  z=globals()[name]()
  assert z.count('{')==z.count('}') and 'getenv("MODE")'not in z and 'equinox.show'not in z
  block=z[z.index('struct Equinox{'):z.index('} equinox;')]
  for tag in 'audit checked begun fast promoted diff errors met'.split():assert tag not in block
  print(name,len(z),flush=True)
  if 'inspect'not in os.environ:squeeze(name,z,565,67400)
