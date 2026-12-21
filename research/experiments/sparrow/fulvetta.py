from reservoir import *
def fulvetta():return account(kagu(),1)
def pintail():return account(kagu(),2+8+64)
def roller():return account(kagu(),4+16+128)
if __name__=='__main__':
 for name in sys.argv[1:]:
  z=globals()[name]()
  assert z.count('{')==z.count('}')and 'getenv("MODE")'not in z and 'reserve0.forced'not in z
  print(name,len(z),flush=True)
  if 'inspect'not in os.environ:squeeze(name,z,565,67400)
