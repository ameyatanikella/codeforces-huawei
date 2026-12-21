"""Measure time use per interval, with paired directions of adjustment."""
from meridian import gallinule,kagu,sys,os,squeeze,b,d,medium_gate
def test(z,k=None):
 def replace(a,t):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,t)
 body=(d/'cadence.inc').read_text()
 if k is None:
  body=body.replace('LOGS','double bins[4][6]{};').replace('REPORT','''double*m=bins[min(3,int(4*t))];
  ++m[0];m[1]+=cost;m[2]+=q;m[3]+=target;m[4]+=adjust;m[5]+=target*adjust;
  if(!(isfinite(q)&&q>0&&fast>0&&target>0&&isfinite(adjust)))abort();''')
  replace(' propagateWindows();',' propagateWindows();cadence.mode=atoi(envs("MODE","0"));')
  replace('purse.reset();closeWindows();','''fprintf(stderr,"cadence %ld %ld",iters,accepted);
 for(auto &line:cadence.bins)for(double x:line)fprintf(stderr," %.8g",x);
 fprintf(stderr,"\\n");purse.reset();closeWindows();''')
 else:
  body=body.replace('int mode=0;',f'static constexpr int mode={k};').replace('REPORT','').replace('LOGS','')
  for flag in [8,16,64]:
   if not k&flag:body='\n'.join(s for s in body.splitlines()if not s.strip().startswith(f'if(mode&{flag})'))
  if not k&128:body=body.replace('return mode&128?sqrt(q):1.;','return 1.;')
 replace('struct Filter{',body+'\nstruct Filter{')
 replace('    int changes=0;\n    for(int i=0;i<N;i++){','''    double gainTime=mainPass&&shortlist?cadence.measure(frac,target):1.;
    int changes=0;
    for(int i=0;i<N;i++){''')
 replace('clamp(-lambda*log(.025','clamp(-lambda*gainTime*log(.025')
 return z
if __name__=='__main__':
 for k in [None,1,2,5,9,17,33,65,129,257]:
  z=medium_gate(test(gallinule(),k))
  assert z.count('{')==z.count('}')
  print(k,len(z))
  if k is None and 'inspect'not in os.environ:
   p=b/'cadence.cpp'
   if p.exists():assert p.read_text()==z
   else:p.open('x').write(z)
