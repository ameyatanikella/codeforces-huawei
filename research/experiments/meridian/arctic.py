from north import *
from dualend import close2
from gapval import gapval
from focus import focus
from resolve import m7,m9
def arctic(z,idx=0):
 # Overlay new policies on Apex without changing its cooling schedule
 # or admissible loss for continuing a repair.
 z=fixed(z)if not idx&16 else z
 z=replace(z,'static int retried;','static bool retried;')
 if idx&1:
  z=close2(z).replace('atoi(envs("TRIAL","0"))','0')
 if idx&2:z=m7(gapval(z,35))
 if idx&4:z=m9(focus(z,9))
 if idx&8:
  from sprout import sprout
  z=sprout(z,32)
 if not idx&32:z=z.replace('fade=.075;','fade=.058;').replace('limitR=.34;','limitR=.50;')
 return replace(z,'static bool retried;','static int retried;')
def arctic_set(items):
 from cpu import cpu
 return {f'cpu_arc{i}':cpu(arctic(source(),i))for i in items}
def checkitems():
 from crossing import audit
 def checked(z):
  z=replace(z,'struct Filter{','static int debt=0;\nstruct Filter{')
  return audit(z)
 return {'arcAv':checked(arctic(source(),7)),'arcBv':checked(arctic(source(),11))}
if __name__=='__main__':
 items=[1,2,3,4,7,8,10,11,19]
 if len(sys.argv)==1:print({q:len(k)for q,k in (arctic_set(items)|checkitems()).items()})
 else:
  from cpu import cpumany
  cpumany({f'arc{i}':arctic(source(),i) for i in items})
  many(checkitems())
