from release5 import *
from cpu import cpumany
# A conditional choice model, fitted on generated routes only. Predict the
# next alternative, conditional on a change. No baseline path in release.
def compass(z,m=None):
 key='static int cm;' if m is None else 'static constexpr int cm='+str(m)+';'
 z=replace(z,'static double rent;',key+'\nstatic double rent;')
 if m is None:z=replace(z,' propagateWindows();',' cm=atoi(envs("TRIAL","0"));propagateWindows();')
 z=replace(z,'  int k=count++;\n  while(k&&key[k-1]<value)', '''  double f0=p<0?0.:forgone*r-bid[v]*r;
  double a0=clamp(pu,-.6,2.),b0=clamp(pv,-.6,2.);
  double alt=11.26*reg+.19*z-6.43*max(0.,reg)-3.82*min(1.,fee)-2.74*f0
     -3.35*di/N-.224*min(1.,di/18)-.067*(i>j)-.067*(di<=4)
     -1.01*min(.6,.04*du)-.65*min(.6,.04*dv)-1.425*min({1.,a0+.09*du,b0+.09*dv})
     -.815*a0-.747*b0+min(a0,b0);
  double gain=cm&1?.32:cm&2?.93:.643;
  value+=gain*(.477*alt-value-(i+1==j)*(cm&4?5.:2.4)-(p>=0?trust[p]*(cm&8?.082:.022):0.));
  int k=count++;
  while(k&&key[k-1]<value)''')
 return z.replace('limitR=.50;','limitR=.34;')
def baseline(m=128):return rank(kagu(),m)
if __name__=='__main__':
 from crossing import audit
 z={'compass':compass(baseline()),'compassN':compass(rank(corrected(source(),1),128))}
 if len(sys.argv)>1:
  many({'compassAud':audit(replace(z['compass'],'struct Filter{','static int debt=0;\nstruct Filter{'))})
  cpumany(z)
 else:print({k:len(v)for k,v in z.items()})
