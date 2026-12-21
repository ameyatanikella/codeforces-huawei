from ferry import *
from frontier import frontier
from retention import retention
# Freeze the screened modes for the competition builds.
policies8={
 'mr84':(0,16,None,None),'mr85':(1,83,None,None),'mr86':(0,3,None,None),
 'mr87':(0,None,0,None),'mr88':(0,None,1,None),'mr89':(1,None,34,None),
 'mr90':(0,None,None,0),'mr91':(0,None,None,6),'mr92':(0,None,None,128),
 'mr93':(0,83,None,None),'mr94':(1,16,None,None),'mr95':(0,0,None,None),
 'mr96':(0,None,None,None,4),'mr97':(0,None,None,None,133),'mr98':(0,None,None,None,4101),
 'mr99':(0,None,None,None,4,1),'mr100':(1,None,None,None,4,1)
}
def assemble(n,f,d,r,b=None,w=0):
 z=route(n)
 if b!=None:z=specialize(beacon(z,b),b)
 if r!=None:z=retention(z,r)
 if d!=None:z=frontier(z,d)
 if f!=None:z=ferry(z,f)
 if w:z=polarize(z,w)
 if n:z=strip_unused(lean(z))
 return trim(z)
def program(name):
 return assemble(*policies8[name])
def issue(x,a):
 print(x,len(a),flush=True)
 if os.getenv('DRY'):return
 export(x,a,not os.getenv('DRYRUN'))
 if os.getenv('CPU'):
  from cpu import published,cpumany
  cpumany(published([x]))
if __name__=='__main__':
 for x in sys.argv[1:]:issue(x,program(x))
