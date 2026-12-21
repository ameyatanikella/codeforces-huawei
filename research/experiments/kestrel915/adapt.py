from market import *
def adapt(z):
 z=change(z,' const double curve=0.11,cooldown=1,stopsoft=0.982,CH=0.059,fade=.058;', ''' const double curve=.11,cooldown=1,stopsoft=.982,CH=.059;
 double span0=0.;
 for(int i=0;i<N;i++)span0+=hi[i]-lo[i];
 double freedom=span0/(N*N),fade=.058;''')
 z=change(z,'   chance=frac<.42?10:11;', '''   chance=frac<.42?12:13;
   // Follow available movement. Increase the number of competing cuts
   // when dependencies make most preferred joins impossible.
   if(shortlist){
    double space=clamp((freedom*N/(N+arcs)-.04)*2.1,0.,1.);
    double travel=clamp(flow.turn/(.16+.48*(1-frac)),0.,1.);
    double open=.7*space+.3*travel;
    fade=.067+.065*open;
    limitR=.399-.167*open;
    nextK=arcs>N?32:open>.53?20:26;
    coalP=7;
   }''')
 return z.replace('strength=.855;', 'strength=.855-.145*clamp((N-180)/300.,0.,1.);')
def reset(z):
 # Oscillate the pressure between the best legal answer and the working order.
 return recover(z).replace('frac>.87?3.:10.','frac>.87?7.:20.').replace('frac+.034','frac+.052').replace('1.26-2.5','1.40-2.25')
def recipe(name):
 z=base()
 for step in name.split('_'):z=globals()[step](z)
 return z
if __name__=='__main__':
 for name in sys.argv[1:]:
  method,_,label=name.partition(':')
  build(label or method,recipe(method),bool(label))
