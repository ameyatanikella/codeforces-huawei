from pathlib import Path
import sys
name=sys.argv[1]
s=Path('research/sources/former_names/solver_undertow.cpp').read_text()
s=s.replace('#if defined(_WIN32) || defined(MOCK_WIN)\n','')
s=s[:s.index('#else\n#include <sys/resource.h>')]+s[s.index('static double elapsed()'):]
s=s.replace(' double reflect=.45;', ''' double reflect=.45;
 // Move a hot interval over the order. Charges and true scores remain
 // global, and moves outside the interval continue at lower temperature.
 int center=0,radius=0;
 double pulse=.32,baseT=invT,hot=1.;
 RNG region(291734);''')
s=s.replace('   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));','''   baseT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));
   if(soft&&frac>=pulse&&frac<.94){
    center=BADN&&region.range(3)?s.pos[BADA[region.range(BADN)]]:region.range(N);
    pulse=frac+.021;
    radius=max(12,N/10);
   }
   hot=soft&&frac>.32&&frac<.94?1.+.74*max(0.,(pulse-frac)/.021):1.;''')
s=s.replace('  extension=recovery/invT;','  invT=baseT;\n  extension=recovery/invT;')
s=s.replace('  double d=deltaF(s,m,1,price);\n  if(soft){','''  if(soft&&hot>1.){
   double factor=min({abs(m.a-center),abs(m.b-center),abs(m.c-center)})<=radius?hot:.91;
   invT/=factor;extension*=factor;
   if(carry>=0)carry*=factor;
  }
  double d=deltaF(s,m,1,price);
  if(soft){''')
if name=='frontx':
 s=s.replace('N/10);\n   }\n   hot','N/6);\n   }\n   hot').replace('.74*max(0.,(pulse','.39*max(0.,(pulse').replace('hot:.91','hot:.77')
if name=='eddyx':
 s=s.replace('N/10);\n   }\n   hot','N/18);\n   }\n   hot').replace('.74*max(0.,(pulse','1.44*max(0.,(pulse').replace('hot:.91','hot:.96').replace('frac+.021','frac+.009').replace('(pulse-frac)/.021','(pulse-frac)/.009')
assert s.count('extension*=factor')==1
Path('research/sources/former_names/solver_'+name+'.cpp').write_text(s)
