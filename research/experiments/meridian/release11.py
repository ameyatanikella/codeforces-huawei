from release9 import axis, parts, route, issue, trim, strip_unused,lean, make
from contract40 import contract
from tilt39 import tilt
from latitude38 import latitude,fix,r4,issue10
from cpu import *
from crossing import audit
def fresh(k):
 if k in ('mr116','mr117'):return make(k)
 if k in ('mr137','mr138','mr139','mr140','mr141'):
  return latitude(fix(5)if k=='mr141'else r4(),{'mr137':7,'mr138':15,'mr139':47,'mr140':175,'mr141':15}[k])
 n,ad,part,cost,tiltmode={
 'mr127':(0,4,None,None,None),'mr128':(0,4,0,None,None),
 'mr129':(0,74,0,None,None),'mr130':(1,74,None,None,None),
 'mr131':(1,4,0,None,None),'mr132':(0,None,None,0,None),
 'mr133':(0,None,0,0,None),'mr134':(0,None,None,None,1),
 'mr135':(0,4,0,0,None),'mr136':(0,4,512,None,None)
 }[k]
 z=route(n)
 if cost!=None:z=contract(z,cost)
 if ad!=None:z=axis(z,ad)
 if part!=None:z=parts(z,part)
 if tiltmode!=None:z=tilt(z,tiltmode)
 if n:z=strip_unused(lean(z))
 return trim(z)
if __name__=='__main__':
 if sys.argv[1]=='build':
  zs={'mix'+k[2:]:fresh(k) for k in sys.argv[2:]}
  p={'cpu_'+k:cpu(z)for k,z in zs.items()}
  for k,z in zs.items():
   if k in ('mix128','mix135'):p[k+'Aud']=audit(replace(z,'struct Filter{','static int debt=0;\nstruct Filter{'))
  many(p)
 else:
  for k in sys.argv[1:]:
   z=fresh(k);print(k,len(z),flush=True)
   if not os.getenv('DRY'):
    if int(k[2:])>=137:issue10(k,z,not os.getenv('DRYRUN'))
    else:issue(k,z)
