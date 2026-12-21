"""Release-only specialization of the tested eight-lane window evaluator.
Only active when at least one location window is restricted. A valid lane
adds at most 8*20 per chunk. With 500 jobs a lane sum is at most 10080.
The reject predicates are monotone in the accumulated penalty.
"""
from falcon import *
from wren import select

def stoop(z,kind=7):
 # No unknown padding values in the masked last vector, including in
 # comparisons and subtractions done ahead of the mask.
 z=z.replace('LOK[528],HIK[528],weight[528];','LOK[528]{},HIK[528]{},weight[528]{};')
 h=(d/'blink.inc').read_text()
 h=h[:h.index(' template<class Reject>bool run(')].replace('bool packed(', 'bool run(')
 h=h.replace('  int i=from;', '  if(from>to)return true;\n  int i=from;')
 h=h.replace('vector_size(', '__vector_size__(').replace('memcmp(', '__builtin_memcmp(')
 if kind&1:h=h[:h.index('  if(to-i<3')]+h[h.index('  static const V'):]
 else:h=h.replace('&&!(fastwindow&1)','')
 if kind&2:h=h[:h.index('   if(!(fastwindow&2)')]+h[h.index('   V stop='):]
 else:h=h.replace('!(fastwindow&2)&&','')
 if kind&4:h=h[:h.index('   if(!(fastwindow&4)')]+h[h.index('  }\n  if(fastwindow&4)'):].replace('if(fastwindow&4)','')
 else:
  h=h.replace('if(!(fastwindow&4))','')
  h=h[:h.index('  if(fastwindow&4)')]+h[h.index('  return !reject(diff);',h.index('  if(fastwindow&4)')):]
 a=z.index(' template<class Reject>bool run(int from,')
 z=z[:a]+h+z[z.index(' template<class Reject>int delta(',a):]
 assert 'fastwindow' not in z and '__vector_size__' in z
 return z

def ibis():return stoop(falcon())
def kite(mode=511):return stoop(falcon(mode))
if __name__=='__main__':
 for name in sys.argv[1:]:squeeze(name,globals()[name](),535,66330)
