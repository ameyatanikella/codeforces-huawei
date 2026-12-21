from profile import b,base
from branch import counts
from pathlib import Path
d=Path('research/experiments/v44')
def modify(s,params=None):
 src=(d/'compass.inc').read_text()
 keys=dict(BIAS=9,RANGE=90,NEAR=3,SCAN=8,CAP=1.4,REBATE=.73,HEAT=.88,BASE=.25,EVERY=127,BEGIN=.15)
 values='' if params is not None else ''.join('static const '+('int 'if type(y)is int else 'double ')+'C'+k+'='+('atoi'if type(y)is int else 'atof')+'(envs("C_'+k+'","'+str(y)+'"));\n' for k,y in keys.items())
 def val(k):return 'C'+k if params is None else str(params.get(k,keys[k]))
 for k in keys:src=src.replace(k,val(k))
 s=s.replace('static void anneal(',values+src+'\nstatic void anneal(')
 assert s.count('static bool compass')==1
 s=s.replace('  if(shortlist&&iters%GRate==0){','''  if(soft&&fraction>='''+val('BEGIN')+'''&&!((iters+1)&'''+val('EVERY')+''')){
   if(!compass(s,rng,m,invT,price,carry))continue;
  }else if(shortlist&&iters%GRate==0){''')
 # Make sure the sampled turn does not overlap with the heat-bath.
 s=s.replace('&&!(iters&CEVERY)&&iters%GRate!=0','&&!((iters+1)&CEVERY)')
 return s
if __name__=='__main__':(b/'compass.cpp').write_text(modify(counts(base())))
