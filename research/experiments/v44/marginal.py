"""Endpoint-resolved feedback from costs, directed links and soft feasibility."""
from profile import base,b
from branch import counts
from pathlib import Path
import re
def alter(s,cfg=None,check=False):
 defaults=dict(BILL=1.,CHARGE=.4,LINK=1.,CAP=.85,RATE=.13,STEP=.35,SIDE=.5,BEGAN=.095,UNTIL=.982,EVERY=16383,GAIN=4.5,WEAK=0.)
 fields=''if cfg is not None else ''.join('static const '+('int ' if type(d)==int else 'double ')+'F44'+k+'='+('atoi'if type(d)==int else 'atof')+'(envs("F_'+k+'","'+str(d)+'"));\n'for k,d in defaults.items())
 def v(k):return 'F44'+k if cfg is None else str(cfg.get(k,defaults[k]))
 code=Path('research/experiments/v44/marginal.inc').read_text()
 if check:
  code=code.replace('  double rho=seen?', '''  double raw=0,dx=0;
  for(int k=0;k<=N;k++)raw-=res[k]+bid[k];
  raw=LINK*(raw+s.G*q-.002*s.E)-CHARGE*pressure*w.total;
  ll off=0;
  for(int j=0;j<N;j++)off+=L0*PIN[j]+O[j]*POUT[j];
  raw-=BILL*(s.cost-off)*INV_B;
  double rho=seen?''')
  code=code.replace('   double x=tail-','''   dx+=.5*(tail+head);
   double x=tail-''')
  code=code.replace('  ++seen;', '''  if(abs(raw-dx)>1.e-9*(1.+abs(raw)))abort();
  ++seen;''')
  code=code.replace(' int seen=0;', ''' int seen=0;
 ~Marginal(){fprintf(stderr,"checked %d\\n",seen);}''')
 for k in defaults:code=re.sub(r'\b'+k+r'\b',v(k),code)
 s=s.replace('static const double drop=',fields+code+'\nstatic const double drop=')
 s=s.replace('  int k=count++;\n  while(k&&key[k-1]<value){','''  if(feedback.live)value+='''+v('GAIN')+'''*feedback.value[u][v];
  int k=count++;
  while(k&&key[k-1]<value){''')
 if cfg is None or cfg.get('WEAK'):
  s=s.replace('static void refreshBad(', 'static double boost(int,int);\nstatic void refreshBad(').replace('v-max(v,BESTV[a])-gammaX*bid[b],a','v-max(v,BESTV[a])-gammaX*bid[b]+boost(a,b)*(.001+38*min(.01,s.invQG)),a')
  s=s.replace('} feedback;', '} feedback;\nstatic double boost(int a,int b){return feedback.live?'+v('WEAK')+'*feedback.value[a][b]:0.;}')
 s=s.replace('   if(mainPass&&shortlist&&!(iters&16383))flow.observe', '   if(soft&&!(iters&'+v('EVERY')+'))feedback.learn(s,win,pressure,frac);\n   if(mainPass&&shortlist&&!(iters&16383))flow.observe')
 assert 'if(feedback.live)value' in s
 return s
if __name__=='__main__':
 (b/'dividend.cpp').write_text(alter(counts(base())))
 (b/'dividend_check.cpp').write_text(alter(counts(base()),dict(EVERY=1023),True))
