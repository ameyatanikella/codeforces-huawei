from orchard import *
def whimbrel():return pulse(dunlin(),1)
def swan():return pulse(dunlin(),2|8|1024)
def goldcrest():return pulse(dunlin(),8192|8|32)
if __name__=='__main__':
 for name in sys.argv[1:]:
  z=globals()[name]()
  assert z.count('{')==z.count('}')and 'getenv("MODE")'not in z and 'orchard.show'not in z
  print(name,len(z),flush=True)
  if 'inspect'not in os.environ:squeeze(name,z,565,67400)
