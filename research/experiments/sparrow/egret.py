"""Ablate four ways to use the price signal.
Coot (see fulmar.py) changes only the opening surcharge. Egret changes
only which existing edges trigger neighborhood searches. Drongo measures
the aggregate opportunity across the route and responds early. Kiwi
combines the anchor and price changes while the trajectory is still hot."""
from expense import *
def egret():return savings(dunlin(),0)
def drongo():return savings(dunlin(),16384|1024)
def kiwi():return savings(dunlin(),8192|4096|64)
if __name__=='__main__':
 for name in sys.argv[1:]:
  z=globals()[name]()
  assert z.count('{')==z.count('}')and 'getenv("MODE")'not in z and 'expense.show' not in z
  print(name,len(z),flush=True)
  if 'inspect'not in os.environ:squeeze(name,z,565,67400)
