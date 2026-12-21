from build import *
from arrival import arrival
from rally import rally
from cpu import cpu
from crossing import audit
def checked(s):return audit(replace(s,'struct Filter{','static int debt=0;\nstruct Filter{'))
def generate():
 z=kagu()
 models={'rally':rally(z),'arrival':arrival(z)}
 return {**{'cpu_'+a:cpu(x) for a,x in models.items()},**{a+'Aud':checked(x)for a,x in models.items()}}
if __name__=='__main__':
 d=generate()
 if len(sys.argv)>1:many(d)
 else:print({k:len(v)for k,v in d.items()})
