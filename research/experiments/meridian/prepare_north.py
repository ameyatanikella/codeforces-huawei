from arctic import *
from publish import trim,compact
def lean(z):
 # The two random moves are no longer called by this solver. Their
 # builders and crossing scores do not contribute to the search.
 z=section(z,'static inline bool four(const State&','static inline bool fourPrec(', '')
 z=section(z,'// A pair of cuts gets a score','// Rotating three cuts i -> j -> k', '')
 z=section(z,' scan=2;term=.6;', ' const double live=', '')
 z=replace(z,'swap(res[i],bid[i]);xc[i]=0;', 'swap(res[i],bid[i]);')
 z=replace(z,'   swap(merit[i][j],merit[j][i]);swap(tax', '   swap(tax')
 return z
def north(name):
 z=source()
 if name in ['mr14','mr15','mr16']:
  z=corrected(z,dict(mr14=1,mr15=0,mr16=2)[name])
 elif name in ['mr17','mr18','mr19','mr20','mr21','mr22','mr23','mr24']:
  idx=dict(mr17=1,mr18=2,mr19=3,mr20=4,mr21=7,mr22=8,mr23=10,mr24=11)[name]
  z=arctic(z,idx)
 else:raise ValueError(name)
 return trim(lean(z))
if __name__=='__main__':
 for name in sys.argv[1:]:
  z=north(name)
  if os.getenv('DRY'):print(len(z))
  else:compact(name,z)
