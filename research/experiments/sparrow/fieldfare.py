from marina import *
def fieldfare():return earn(kagu(),1)
def catbird():return earn(kagu(),2)
def forktail():return earn(kagu(),1+64+16)
if __name__=='__main__':
 for name in sys.argv[1:]:
  z=globals()[name]()
  assert z.count('{')==z.count('}')and 'getenv("MODE")'not in z and 'marina.altered'not in z
  print(name,len(z),flush=True)
  if 'inspect'not in os.environ:squeeze(name,z,565,67400)
