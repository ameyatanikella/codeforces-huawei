from pathlib import Path
import re,collections
from shrink import compact
exec(open('b4.py').read().rsplit('put()',1)[0])
params={'EVERY':'128','SPAN':'2','TRIES':'6','BETA':'.5','SLOPE':'1.35'}
s=re.sub(r'at(?:of|oi)\(envs\("([A-Z0-9]+)","([0-9.]+)"\)\)',lambda m:params.get(m[1],m[2]),s)
rep('static double betaS,slopeS,ctrlS;','')
rep(' betaS=.5;slopeS=1.35;ctrlS=0;', '')
rep('merit-=betaS*','merit-=.5*')
rep('slopeS*','1.35*')
cut('      double x=max(0.,(u-.32)/.68);','      feasibleSamples=0;', '      control=clamp(control*exp(.10*(CH*.18-feasibleSamples/32.0)),.04,4.0);\n')
rep('Routing v27b.','Routing v33.')
rep('  int k=plus?at:at+1;', '''  // The nearest possible landing gap gives a cheap estimate of the
  // context cost. The chosen block then gets a full gap scan.
  int k=plus?at:at+1;''')
rep('  double f=val(l,U)', '''  // This price ranks gaps only. The ordinary acceptance rule evaluates
  // the actual rotation, including both blocks and all constraints.
  double f=val(l,U)''')
rep('int width=d+(span?r.range(span):0),','int width=d+r.range(span),')
s='\n'.join(l.rstrip()for l in s.splitlines())+'\n'
