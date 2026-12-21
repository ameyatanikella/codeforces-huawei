from common import *
import re
def jump(s,cfg=None):
 opts=dict(START=.33,PERIOD=131072,ROWS=72,HORIZON=320,KEEP=.45,HEAT=1.12)
 params=''
 for k,z in opts.items():
  params+='static const '+('int 'if type(z)==int else 'double ')+'jp'+k+'='+('atoi'if type(z)==int else 'atof')+'(envs("J_'+k+'","'+str(z)+'"));\n'
 def arg(t):
  return re.sub(r'\b('+'|'.join(opts)+r')\b',lambda m:'jp'+m[0] if cfg is None else str(cfg.get(m[0],opts[m[0]])),t)
 code=(d/'draw.inc').read_text()
 s=sub(s,'static Trellis net;', 'static Trellis net;\n'+(params if cfg is None else '')+arg(code))
 call='''   if(soft&&frac>=START&&frac<.968&&net.n>2&&!(iters&(PERIOD-1)))
    if(paths.draw(s,win,pivotRng,price,pressure,1./invT,min(ROWS,net.n+1),KEEP,HEAT,deadline))++x44;
'''
 if cfg is not None:call=call.replace('if(paths.draw','paths.draw').replace('deadline))++x44','deadline)')
 return sub(s,'   if(mainPass&&shortlist)net.save(s,frac);','   if(mainPass&&shortlist)net.save(s,frac);\n'+arg(call))
if __name__=='__main__':write('jump',jump(counts(base())))
