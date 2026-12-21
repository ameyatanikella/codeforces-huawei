"""Cross the scheduling changes identified on the first two Spectrum panels
with the smoothed assignment. Keep the four cases as a 2x2 comparison."""
from ruff import *
from shrike import efficient
def schedule(z,gate=True,dense=True,quick=True):
 if gate:z=efficient(z,'.56*(.45+frac)')
 if dense:
  assert z.count(' const int chance=8, GRate=256;')==1
  z=z.replace(' const int chance=8, GRate=256;', ' int chance=8;const int GRate=256;')
  z=z.replace('   if(soft&&frac>=reflect', '   chance=frac<.42?10:13;\n   if(soft&&frac>=reflect')
 if quick:
  assert z.count('timeoutR=17;')==1
  z=z.replace('timeoutR=17;', 'timeoutR=6;')
 return z
def vireo():return schedule(ibis())
def auk():return ruff0(vireo())
if __name__=='__main__':
 for name in sys.argv[1:]:squeeze(name,globals()[name](),560,67600)
