from beacon import route
from build import *
from crossing import audit
from cpu import cpu
def orbit(z,m=None):
 a=(D/'orbit.inc').read_text()
 if m is None:z=replace(z,' propagateWindows();',' orbit.mode=atoi(envs("TRIAL","0"));propagateWindows();')
 else:a=replace(a,' int mode=0;',f' static constexpr int mode={m};')
 z=replace(z,'struct Survival{',a+'\nstruct Survival{')
 z=replace(z,'  extension=recovery/invT;','''  extension=recovery/invT;
  if(soft&&fraction>=(orbit.mode&256?.54:.13)&&!(iters&(orbit.mode&512?15:orbit.mode&1024?255:63))){
   if(orbit.place(s,win,rng,price,pressure,invT))++accepted;
  }''')
 return z
if __name__=='__main__':
 a=orbit(route())
 b=orbit(kagu().replace('limitR=.50;','limitR=.34;'))
 c=audit(replace(a,'struct Filter{','static int debt=0;\nstruct Filter{'))
 print(len(a),len(b))
 if 'build'in sys.argv:many({'cpu_orbit':cpu(a),'cpu_orbitD':cpu(b),'orbitAud':c})
