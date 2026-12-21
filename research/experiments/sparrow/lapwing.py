"""Trade immediate recovery against rotation diversity.
Fit two slopes in separate training runs. Interpolate once per cooling
interval. Curlew and Jacana pair the same schedule with different gates.
Chough and Dunlin share a gate, but Chough restricts the candidate shift
to empirically observed evidence. No weights come from judge outcomes."""
from curlew import *
from spray import models,fields
def phase(z):
 a=z.index('  double key=',z.index('struct Filter{'))
 end=z.index('  bool accept=key>=boundary;',a)
 coef=models()
 x=coef[5];y=coef[6];cols=[]
 expr=''
 for i,(items,prep) in enumerate(fields[:2]):
  expr+=prep+('  key+='if i else '  double key=')
  parts=[]
  for j,h in items.items():
   if not(x[j]or y[j]):continue
   parts.append('coef['+str(len(cols))+']*('+h+')')
   cols.append(j)
  expr+='+'.join(parts)+';\n'
 expr+='  key-=coef['+str(len(cols))+']+.9926;\n'
 cols.append(48)
 assert all((not t or j in cols)for q in (x,y)for j,t in enumerate(q))
 z=z[:a]+expr+z[end:]
 fmt=lambda r:','.join(format(r[k],'.6g')for k in cols)
 decl='''struct Filter{
 double coef['''+str(len(cols))+'''];
 void adapt(double f){
  static constexpr double gain0[]={'''+fmt(y)+'''};
  static constexpr double both[]={'''+fmt(x)+'''};
  // Prefer direct gain when many profitable moves are left.
  double t=clamp((f-.14)*1.56,0.,1.);
  for(int j=0;j<'''+str(len(cols))+''';j++)coef[j]=gain0[j]+(both[j]-gain0[j])*t;
 }'''
 assert z.count('struct Filter{')==z.count('fraction=frac;')==1
 return z.replace('struct Filter{',decl).replace('fraction=frac;', 'fraction=frac;filter0.adapt(frac);')
def lapwing():return phase(dunlin())
def jacana():return recur(spray(skua(),fixed=5))
def chough():return preference(dunlin(),False,'.59','.126')
if __name__=='__main__':
 for name in sys.argv[1:]:
  z=globals()[name]()
  assert 'testBit('not in z and 'gradientMask'not in z and 'cedarMode'not in z and 'getenv("MODE")'not in z
  if name=='lapwing':assert 'key-=coef[' in z and 'filter0.adapt(' in z
  print(name,len(z),flush=True)
  if 'inspect'not in os.environ:squeeze(name,z,565,67400)
