from resin import *
def kagu():
 z=dunlin();assert z.count('limitR=.34;')==1
 return z.replace('limitR=.34;','limitR=.50;')
def myna():return adapt(dunlin(),8)
def macaw():return adapt(dunlin(),8+1+2+4+2048)
if __name__=='__main__':
 for name in sys.argv[1:]:
  z=globals()[name]()
  assert z.count('{')==z.count('}')and 'getenv("MODE")'not in z and 'resin.show'not in z
  print(name,len(z),flush=True)
  if 'inspect'not in os.environ:squeeze(name,z,565,67400)
