"""Keep O3 for the walk and O1 on rarely used fallbacks. Do not change
optimization options for the standard library headers. This follows the
two compiler timeouts of 402902266.  The exact and budget searches remain."""
from vireo import *
from rail import solver as replace_filter
def trim_compile(z):
 starts='#if defined(__GNUC__) && !defined(__clang__)\n#pragma GCC optimize("O3")\n#endif\n'
 assert z.startswith(starts) and not re.search(r'\bCW\b',z)
 z=z[len(starts):]
 z=z.replace("using namespace std;",'''#if defined(__GNUC__) && !defined(__clang__)
#pragma GCC optimize("O3")
#define CW __attribute__((__optimize__("O1"),__noinline__))
#else
#define CW
#endif
using namespace std;''')
 for f in ('propagateWindows','sidneyOrder','jointSeeds','cycleCoverPath','mergeChains','frontierSearch','exactBudget','smallSearch','exactWindowDP'):
  m=re.search(r'^static (?:void |vector<int>|bool )'+f+r'\(',z,re.M)
  assert m,f
  z=z[:m.start()]+'CW '+z[m.start():]
 return z
def sora():return trim_compile(vireo())
def petrel():return trim_compile(schedule(kite(),quick=False))
def plume(model=2):return trim_compile(replace_filter(vireo(),model))
if __name__=='__main__':
 for name in sys.argv[1:]:
  z=globals()[name]()
  print(name,'source',len(z))
  squeeze(name,z,560,67600)
