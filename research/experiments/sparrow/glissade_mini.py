"""Reserve space in the 64KiB file by sharing the search and replacing
two-sided rotations. Keep one control without these rotations in the test."""
from glissade import *
def replacePivots(z):
 def cut(a,b):
  nonlocal z
  assert z.count(a)==1,a
  u=z.index(a)
  z=z[:u]+z[z.index(b,u):]
 cut('// Enumerate the two boundaries','// Reversing the route')
 cut('// Take a candidate arc','struct Drift{')
 cut(' static Pivot dual;',' for(;;iters++){')
 cut('   if(soft&&frac>=archStart','   if(mainPass&&shortlist&&frac>=.08')
 assert 'Pivot'not in z and 'archEvery'not in z
 return z
def narrowed(m):
 z=replacePivots(gallinule())
 if m:
  z=insert(z,m)
  assert 'BEFORE'not in z and 'AFTER'not in z and 'AUDIT'not in z
 return medium_gate(z)
if __name__=='__main__':
 for j in [0,1,17,69,1281]:
  z=narrowed(j);print('mode',j,len(z))
 if 'inspect'not in os.environ:save('glissade_base',narrowed(0))
