"""Try different distributions for the main walk's acceptance thresholds on original v38."""
import build
import sys
from pathlib import Path

# Keep every proposal, repair gate and energy check; change the threshold table.
def make(name,early=None,late=None):
    dynamic=early is None
    if dynamic:
        early='atof(envs("POWER","0"))'
        late='atof(envs("LATE","0"))'
    build.s=build.src
    build.rep(' for(int i=0;i<4096;i++)coins[i]=-log((i+.5)/4096.);',''' // When shape is zero the threshold has the original exponential law.
 // Negative shape bounds the loss. Positive shape produces a heavier tail.
 // Preserve the discrete table mean to separate shape from cooling rate.
 auto law=[&](double shape){
  double total=0,ref=0;
  for(int i=0;i<4096;i++){
   double x=-log((i+.5)/4096.);
   ref+=x;
   total+=coins[i]=shape?expm1(shape*x)/shape:x;
  }
  for(double&x:coins)x*=ref/total;
 };
 law('''+early+''');
 bool changed=false;''')
    build.rep('   double frac=(t-start)*invDur;fraction=frac;','''   double frac=(t-start)*invDur;fraction=frac;
   if(!changed&&frac>=.65){
    changed=true;
    law('''+late+''');
   }''')
    if dynamic:
        build.instrument()
        source=build.s
    else:
        build.rep('Routing v38.', 'Routing v40.')
        (build.out/(name+'_readable.cpp')).write_text(build.s)
        source=build.solve(build.s,goal=64600)
        assert len(source.encode())+source.count('\n')<=65536
    (build.out/(name+'.cpp')).write_text(source)

if __name__=='__main__':
    make(*sys.argv[1:])

