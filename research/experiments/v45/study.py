from common import *
import re
def policy(s,config=None):
 opts=dict(BEGIN=.34,PERIOD=262144,ROWS=128,WIDTH=.25,REL=.5,PUSH=1.7,FOCUS=0,MODE=0,PRICE=1.,WINDOW=1.)
 def param(k):
  if config is None:return 'op'+k
  return str(config.get(k,opts[k]))
 def part(s):
  return re.sub(r'\b('+'|'.join(opts)+r')\b',lambda m:param(m.group()),s)
 def inj(x,y):
  nonlocal s
  s=sub(s,x,part(y))
 fields=''
 if config is None:
  for k,z in opts.items():
   fields+='static const '+('int 'if type(z)==int else 'double ')+param(k)+'='+('atoi'if type(z)==int else 'atof')+'(envs("A_'+k+'","'+str(z)+'"));\n'
 inj('static double rent;',fields+'''static double rent;
static double advantage[505][505];
static int chosen[505],eligible=0;''')
 code=(d/'policy.inc').read_text().replace('int focus[505],nf=0;', '').replace('focus[','chosen[').replace('nf','eligible').replace('bias[','advantage[').replace(',advantage[505][505]','')
 inj('static Trellis net;', 'static Trellis net;\n'+code)
 inj('  int k=count++;\n  while(k&&key[k-1]<value)', '''  value+=PUSH*advantage[u][v];
  int k=count++;
  while(k&&key[k-1]<value)''')
 for k,ref in [('r',' int x=s.pos[u],e=tableQ[u][(r>>35)&31];'),('a',' int i=s.pos[u]+1,e=tableQ[u][a>>35&31],v=e&65535;')]:
  inj(ref,(''' if(FOCUS&&eligible&&int(WORD>>30&15)<FOCUS)u=chosen[((WORD>>5&65535)*eligible)>>16];
'''+ref).replace('WORD',k))
 inj('   if(mainPass&&shortlist)net.save(s,frac);','''   if(mainPass&&shortlist)net.save(s,frac);
   if(soft&&frac>=BEGIN&&frac<.965&&net.n>2&&!(iters&(PERIOD-1)))
    advice.solve(s,win,1.+(price-1)*PRICE,pressure*WINDOW,min(ROWS,net.n+1));''')
 return s
if __name__=='__main__':
 write('counter',counts(base()))
 write('policy',policy(counts(base())))
