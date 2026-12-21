from aim import *
from light import squeeze
# Start from the two complementary cores. Choose a whole strategy on
# development panels, and measure that choice on new inputs.
def falcon(mode=63):return direct(clean_h(),mode)
def eagle(mode=1023):return direct(linnet(),mode)
if __name__=='__main__':
 for name,f,arg in zip(('falcon','eagle'),(falcon,eagle),sys.argv[1:]):
  mode=int(arg)
  assert 0<=mode<1024
  z=f(mode)
  assert 'aimMode' not in z and 'tide.at-cell.when' in z and 'if(cell.when&&' in z
  squeeze(name,z,535 if name=='falcon' else 540,66330)
