from build import *
from crossing import audit
from cpu import cpu
from sprout import sprout
from ring import ring
from ringCount import measure
z=kagu()
def checked(z):
 return audit(replace(z,'struct Filter{','static int debt=0;\nstruct Filter{'))
a=sprout(z)
b=ring(z)
f={'cpu_sprout':cpu(a),'cpu_ring':cpu(b),'sprAud':checked(a),'ringAud':measure(checked(b))}
if __name__=='__main__':
 if len(sys.argv)>1:many(f)
 else:print({k:len(v) for k,v in f.items()})
