"""Predict recovery in a continuation. Preserve a fast safe comparison
using a cap on the predictor's effect on move priority."""
from rowan_live import *
def capped(z,model=10,factor='.59',cap='.125',when='true',tmp=False):
 z=blend(z,tmp,model,factor,when)
 def sub(x,y):
  nonlocal z
  assert z.count(x)==1,(x,z.count(x))
  z=z.replace(x,y)
 sub('  double best=trained?-1.e40:', '''  // If the ranking update is clipped at this radius, the other
  // admissible candidates still have a usable upper bound.
  double adjust=trained?'''+factor+'*'+cap+'''*scal:0.;
  double best=trained?-1.e40:''')
 sub('    if(gain<=(trained?-extension:(branch?second:best)))continue;', '    if(gain<=(branch?second:best)-adjust)continue;')
 sub('     gain+='+factor+'*(key*scal-gain);','     gain+=clamp('+factor+'*(key*scal-gain),-adjust,adjust);')
 sub('    if(!trained)bound=max(bound,(branch?second:best)-ceiling);', '    bound=max(bound,(branch?second:best)-ceiling-adjust);')
 return z
def stilt(tmp=False):return capped(dunlin(),10,'.59','.125','true',tmp)
def pochard(tmp=False):return blend(dunlin(),tmp,1,'.57')
def noddy(tmp=False):return capped(dunlin(),11,'.84','.18','true',tmp)
if __name__=='__main__':
 for name in sys.argv[1:]:
  z=globals()[name]('temp'in os.environ)
  assert z.count('{')==z.count('}')and 'compass0'not in z and 'getenv("MODE")'not in z
  print(name,len(z),flush=True)
  if 'temp'not in os.environ:squeeze(name,z,565,67400)
