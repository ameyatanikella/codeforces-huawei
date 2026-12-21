"""Keep the costly optimization level for the main search. Lower it for
seed construction, seldom called procedures, and the final fallbacks."""
from pipit import *
def common(z):
 assert z.count('#pragma GCC optimize("O3")')==1 and not re.search(r'\b(HX|LX)\b',z)
 z=z.replace('#pragma GCC optimize("O3")',r'''#pragma GCC optimize("O1")
#define HX _Pragma("GCC optimize(\"O3\")")
#define LX _Pragma("GCC optimize(\"O1\")")''')
 z=z.replace('#else\n#define CW\n','#else\n#define HX\n#define LX\n#define CW\n')
 z=z.replace('struct State{','HX\nstruct State{')
 z=z.replace('struct Band{','LX\nstruct Band{')
 for a in ['HX\nstruct State{','LX\nstruct Band{','#define LX\n']:assert z.count(a)==1
 return z
def skua():return common(sora())
def grebe():return common(pipit())
def avocet():return common(soften(plume()))
if __name__=='__main__':
 for name in sys.argv[1:]:
  z=globals()[name]()
  print(name,len(z),flush=True)
  squeeze(name,z,565,67400)
