from axis import axis
from dividend import dividend
from parts import parts
from release8 import *
policy9={
 'mr101':(0,None,64,None),'mr102':(0,None,None,2),'mr103':(1,None,0,None),'mr104':(0,None,64,2),
 'mr105':(0,3,64,2),'mr106':(0,None,64,2,4,1),'mr107':(1,None,64,2,4,1),
 'mr108':(0,None,17,None),'mr109':(0,None,130,None),'mr110':(0,None,None,16)
}
def make(k):
 if k in policy9:return assemble(*policy9[k])
 n,fn,m,branch,trust={
 'mr111':(0,axis,74,None,None),'mr112':(0,axis,89,None,None),'mr113':(0,dividend,0,None,None),
 'mr114':(0,dividend,4,None,None),'mr115':(0,dividend,64,None,None),'mr116':(0,parts,0,None,None),
 'mr117':(1,parts,0,None,None),'mr118':(0,axis,121,64,2),'mr119':(0,dividend,0,64,2)
 }[k]
 z=fn(route(n),m)
 if branch!=None:z=frontier(z,branch)
 if trust!=None:z=retention(z,trust)
 if n:z=strip_unused(lean(z))
 return trim(z)
if __name__=='__main__':
 for x in sys.argv[1:]:issue(x,make(x))
