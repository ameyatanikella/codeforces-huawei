"""Use all 16 paired effects, with shrinkage and optional dependence on N.
The number of jobs is the sole conditioning variable. No case IDs, judge
scores, or stored solutions occur in the C++ decision."""
from summit import *
from timberline import data,fit,predict
def controls(name):
 keys,rows=data();assert keys==factorNames
 bysize=name=='topknot'
 inputs=[0] if bysize else []
 model=fit(rows,inputs)
 p={}
 # Continuous effects use main-effect shrinkage based on .07 points/25.
 # For integral dials, round to the nearest number of moves or choices.
 limits={'quick_archive':(3,1),'fan_archive':(3,1),'fan_rate':(10,3),
         'active':(4,3),'coal':(6,2),'depth':(12,4),'cuts':(30,8)}
 dials={'rescue':(.72,.22),'ramp':(1.,.6),'movement':(1.82,.36),
        'allowance':(.5,.18),'credit':(.82,.16),'extension':(1.63,.52),
        'relief':(.855,.11),'archive_time':(.45,.18)}
 def f(x):return ('%.5f'%x).rstrip('0').rstrip('.').lstrip('0') or '0'
 def choose(key,a):
  u=max(-1,min(1,a/.07))
  if key in limits:
   b,r=limits[key]
   k=round(b+r*u)
   return str(k)if key!='fan_rate'else f'(frac<.42?{k}:{k+1})'
  if key=='fade':return f(.058*(.058/.038)**u)
  b,r=dials[key];return f(b+u*r)
 for i,key in enumerate(keys):
  if name=='shriketit':
   p[key]='high' if model[i][0]>0 else 'low'
  else:
   v=[choose(key,predict(model,[n/500],inputs)[i])for n in [150,300,450]]
   val=v[2]
   for j in [1,0]:
    if v[j]!=v[j+1]:val=f'(N<{225+150*j}?{v[j]}:{val})'
   p[key]=val
 return p
def direct(name):
 assert name in ('shriketit','gerygone','topknot')
 return medium_gate(design(kagu(),controls(name)))
if __name__=='__main__':
 for name in sys.argv[1:]:
  z=direct(name)
  assert z.count('{')==z.count('}') and 'hemlock.'not in z and 'envs("MODE"'not in z
  print(name,len(z),flush=True)
  if 'inspect'not in os.environ:squeeze(name,z,572,67400)
