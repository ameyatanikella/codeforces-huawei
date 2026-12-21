from briar import *
def toucan():return laws(dunlin(),2)
def snipe():return laws(dunlin(),3)
def magpie():return laws(dunlin(),8|64)
if __name__=='__main__':
 for name in sys.argv[1:]:
  z=globals()[name]()
  assert z.count('{')==z.count('}')and 'getenv("MODE")'not in z and 'briar.show'not in z
  print(name,len(z),flush=True)
  if 'inspect'not in os.environ:squeeze(name,z,565,67400)
