"""Coucal adds crossing joins. Stork chooses the cut lengths by their
estimated value after unlinking. Mallard mixes in successful old joins,
early cost pressure and a common acceptance coin across the middle gaps."""
from bow import *
def coucal():return bend(dunlin(),1)
def stork():return bend(dunlin(),1|32)
def mallard():
 z=bend(dunlin(),1|16|32|64|2048|16384)
 return z.replace('initprice=.35,','initprice=.605,')
if __name__=='__main__':
 for name in sys.argv[1:]:
  z=globals()[name]()
  assert z.count('{')==z.count('}')and 'getenv("MODE")'not in z and 'bow.show('not in z
  print(name,len(z),flush=True)
  if 'inspect'not in os.environ:squeeze(name,z,565,67400)
