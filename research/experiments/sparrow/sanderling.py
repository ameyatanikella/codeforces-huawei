"""Keep the primary choice. Only use a fitted ordering in the live
state from which a retry is possible. Sanderling includes overlap and
relative deficits. Puffin learns a correction to the original priority."""
import juniper_live as retry
from loon import *
def sanderling():return retry.use_retry(dunlin(),False,4,'.82')
def puffin():return retry.use_retry(dunlin(),False,10,'1.')
if __name__=='__main__':
 if 'preview'in os.environ:
  # Exercise source packing without using the test judge or using
  # synthetic coefficients in any release build.
  def standin(_):
   return [[.1234567 if j in ([0,4,5,6,8,10,12,13,16,17,28,31,34,37] if k==4 else [0,4,8,13,16,28,36]) else 0 for j in range(38)]for k in range(12)]
  retry.coeffs=standin
 for name in sys.argv[1:]:
  z=globals()[name]()
  assert z.count('{')==z.count('}')and 'juniper.phase'not in z and 'getenv("MODE")'not in z
  if 'preview'in os.environ:name='preview_'+name
  print(name,len(z),flush=True)
  squeeze(name,z,565,67400)
