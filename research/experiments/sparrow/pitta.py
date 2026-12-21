"""The gate for recovering a partial chain is independent of the
Metropolis draw. Keep the full range of the continuation credit in
Pitta. In Potoo, reserve deeper exploration for earlier links and
links whose sibling has already failed."""
from kagu import kagu
from stow_recover import *
import os,sys
def replace(z,a,t):
 assert z.count(a)==1,(a,z.count(a))
 return z.replace(a,t)
def pitta():
 z=kagu()
 return replace(z,'double bound=depth?-extension-limitR*scal:0.;','double bound=depth?-extension-pruneR*scal:0.;')
def potoo():
 z=kagu()
 return replace(z,'double bound=depth?-extension-limitR*scal:0.;','''double radius=retried?.64:limitR-.055*min(prevDepth-depth,6);
  double bound=depth?-extension-radius*scal:0.;''')
def bushtit():
 z=rescue(dunlin(),16897)
 assert 'stow.apply' not in z
 z=z[:z.index(' void apply(double until,int limit){')]+z[z.index('} stow;'):]
 return z
if __name__=='__main__':
 for name in sys.argv[1:]:
  z=globals()[name]()
  assert z.count('{')==z.count('}') and 'envs("MODE"' not in z and 'stow.show'not in z
  print(name,len(z),flush=True)
  if 'inspect'not in os.environ:squeeze(name,z,565,67400)
