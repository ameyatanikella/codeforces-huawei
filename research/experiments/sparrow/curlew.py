"""A half-step along directions that were present on both sets of
synthetic panels. Earlier exploration is followed by longer closing
chains, lower mobility and heavier use of remembered links."""
from wigeon import *
def recur(z):
 return combine(z,dict(old='3',memoryRamp='1',rate='.74',slope='.58',filterStep='.0035',
                        target='1.69',fade='.065',coal='6',rebate='.85',hurdle='.071',
                        expiry='3',aversion='.32',mirror='.365',lateFan='11',
                        extend='1.93',cuts='36',earlyDepth='10',lateDepth='13',
                        taxStart='.535',memoExtra='.018'))
def curlew():return recur(skua())
if __name__=='__main__':
 for name in sys.argv[1:]:
  z=globals()[name]()
  assert 'testBit('not in z and 'gradientMask'not in z and 'cedarMode'not in z
  print(name,len(z),flush=True)
  if 'inspect'not in os.environ:squeeze(name,z,565,67400)
