"""Specialize Incline. This branch only orders continuations that need
further repair. A closing rotation always pays the full measured cost."""
from stoop import *
import incline
def compact(z,k):
 assert 8<=k<=11
 src=incline.table().splitlines()[k+1].strip().rstrip(',')
 q=list(map(float,src[1:-1].split(',')))
 assert len(q)==38 and all(x==0 or j in (4,5,6,7,8,10,12,18,32) for j,x in enumerate(q))
 a='    double opt=max({weak(xi,yj),weak(xj,yk),weak(xk,yi)});\n'
 z=z.replace(a+'    gain+=min(ceiling,weightR*opt);',a+'\n    gain+=min(ceiling,weightR*opt);')
 z=incline.prepare(z,'')
 # Discard exploratory policies and model fields that are identically
 # zero in this family. Keep the fitted values in readable form.
 h=z.index('struct Incline{');e=z.index('static bool retried;',h)
 z=z[:h]+z[e:]
 z=z.replace(' incline.init();\n','').replace('incline.phase=frac;','').replace('incline.show(iters,accepted);','')
 z=z.replace('bool rerank0=incline.enabled(depth);','bool rerank0=depth;').replace('incline.cap*scal','.32*scal')
 h=z.index('     gain=incline.eval(');e=z.index('\n',h)
 c=.25*q[12]-.29*q[4]+.34*q[5]+.306*q[8]+.095*q[6]-.027*q[7]
 slope=max(.65,q[4]+.56*q[32])
 expr='''     // Price the continuation against a fitted chance of closing
     // the remaining gap. All coefficients came from simulated inputs.
     double unit=1./scal;
     double weak0=opt*unit,strong=min({l0,l1,l2})*unit,middle=(l0+l1+l2)*unit-weak0-strong;
     double d0=debt*unit;
     double pred0=@4*d0+@5*weak0+@6*middle+@7*strong+@8*min(.7,.9*weak0);
     pred0+=@10*clamp(h.dC*price*INV_B*unit,-1.,1.)+@12*(t<0)+@18*taboo+@32*min(0.,d0+weak0);
     double expected0=(pred0-@base)/@slope-taboo;
     gain+=clamp(.74*(expected0-gain*unit),-.32,.32)*scal;'''
 def literal(x):return '('+format(x,'.11g')+')'
 expr=re.sub(r'@(\d+)',lambda m:literal(q[int(m[1])]),expr)
 expr=expr.replace('@base',literal(c)).replace('@slope',literal(slope))
 z=z[:h]+expr+z[e:]
 assert 'incline.' not in z and 'bonusMax' in z
 return z
def condor(k=11):return compact(stoop(direct(linnet(),7)),k)
def crane(k=11):return compact(ibis(),k)
if __name__=='__main__':
 for w in sys.argv[1:]:
  nm,_,i=w.partition(':')
  squeeze(nm,globals()[nm](int(i or 11)),535,66400)
