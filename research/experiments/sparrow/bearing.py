"""Counterfactual direction choices conditional on a requested connection."""
from workshop import *
import tangent
def make(z):
 z=tangent.make(z)
 def sub(a,t):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,t)
 sub('int it=0,ac=0,x=-1,y=0,h=0,kind=0;', 'int it=0,ac=0,x=-1,y=0,h=0,kind=0,side;')
 sub('  if(!file||z.n<S||f<.019||f>.964||r.range(6))return;', '''  if(!file||z.n<S||f<.019||f>.964||r.range(4))return;''')
 sub('  h=r.range(z.n);kind=branch;', '''  h=r.range(z.n);kind=branch;side=r.range(2);''')
 sub(' bool side=((e>>16)&&((r>>40)&3))?bool(e>>17):bool(r>>42&1);', ' bool side=((e>>16)&&((r>>40)&3))?bool(e>>17):bool(r>>42&1);if(tangent.x>=0)side=tangent.side;')
 sub(' bool side=e>>16&&(a>>40&3)?bool(e>>17):bool(a>>42&1);', ' bool side=e>>16&&(a>>40&3)?bool(e>>17):bool(a>>42&1);if(tangent.x>=0)side=tangent.side;')
 sub('t.arm=kind;t.installed','t.arm=kind+2*side;t.installed')
 sub('   unsigned used=0;', '   unsigned used=0;')
 sub('  auto &target0=tg.f[tg.n++];','''  tangentInput[0]=clamp(value,-14.,14.);
  tangentInput[1]=gap0>8;
  tangentInput[2]=gap1>8;
  tangentInput[5]=min(1.,gap0*.2);
  tangentInput[8]=min(1.,gap1*.2);
  tangentInput[19]=min(m0+.1*du,3.)-min(m1+.1*dv,3.);
  tangentInput[21]=clamp(m0+.1*gap0,-1.,3.)-clamp(m1+.1*gap1,-1.,3.);
  tangentInput[24]=min(5,coalBwd[u]);
  tangentInput[25]=min(5,coalFwd[v]);
  tangentInput[30]=min(4,int(pred[u].size()))-min(4,int(succ[v].size()));
  tangentInput[31]=min(4,int(succ[u].size()))-min(4,int(pred[v].size()));
  tangentInput[35]=double(!gap0)-double(!gap1);
  auto &target0=tg.f[tg.n++];''')
 return z
if __name__=='__main__':save('bearing',safe(make(dunlin())))
