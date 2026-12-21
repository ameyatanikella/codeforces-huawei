from release3 import *
from splice import splice
def program(name):
 a,r,m=dict(mr50=(0,None,128),mr51=(1,None,128),mr52=(0,128,128),mr53=(1,128,128),mr54=(0,None,0),mr55=(0,8,128),mr56=(0,128,0))[name]
 z=corrected(source(),1)if a else kagu()
 if r!=None:z=rank(z,r)
 z=splice(z,m)
 z=replace(z,' int mode=0,attempts=0,width=2,choices=3;',f' static constexpr int mode={m},width=2,choices=3;int attempts=0;')
 z=section(z,' void init(int m){\n  mode=m;width=', ' // An exchange can', '')
 z=replace(z,' exchange0.init('+str(m)+');','')
 return trim(lean(z)if a else z)
if __name__=='__main__':
 for name in sys.argv[1:]:
  z=program(name)
  if os.getenv('DRY'):print(name,len(z))
  elif os.getenv('TRY'):compact(name,z,False)
  else:compact(name,z)
