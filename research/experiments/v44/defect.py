from profile import b,base
from branch import counts
from pathlib import Path
d=Path('research/experiments/v44')
def kernel(config=None):
 z=(d/'relaxed.inc').read_text().rstrip()[:-2]+(d/'defect.inc').read_text()+'\n};\nstatic Dual44 finder;\n'
 pars=dict(LEVEL=1.,BURST=1.2,TAIL=.38,CHOOSE=7,ANCHOR=4,ANGLE=0,DELAY=.2)
 names=''
 for k,v in pars.items():
    name='D'+k
    if config is None:
     typ='int'if type(v)is int else 'double'
     names+='static const '+typ+' '+name+'='+('atoi' if typ=='int' else 'atof')+'(envs("D_'+k+'","'+str(v)+'"));\n'
    if config is not None:name=str(config.get(k,v))
    z=z.replace(k,name)
 return names+z
def change(s,config=None):
 z=kernel(config)
 def val(k):return 'D'+k if config is None else str(config[k])
 s=s.replace('static int oldP=2,',z+'static int oldP=2,')
 s=s.replace(' if(heat>.5&&N>=50)edgePrices', ' if(heat>.5&&N>=50)finder.prepare(s);\n if(heat>.5&&N>=50)edgePrices')
 s=s.replace('    refreshBad(s);','''    refreshBad(s);
    if(soft&&fraction>='''+val('DELAY')+''')finder.observe(s,scale);''')
 for key,ref in [('r',' int x=s.pos[u],e=tableQ[u][(r>>35)&31];'),('a',' int i=s.pos[u]+1,e=tableQ[u][a>>35&31],v=e&65535;')]:
  s=s.replace(ref,(''' if(finder.nl&&(WORD>>32&15)<'''+val('ANCHOR')+'''){
  u=finder.local[((WORD>>10&65535)*finder.nl)>>16];
  if('''+val('ANGLE')+'''&&((WORD>>26)&1)){
   int j=s.pos[u]+int(WORD>>23&7)-3;if(unsigned(j)<unsigned(N))u=s.p[j];
  }
 }
'''+ref).replace('WORD',key))
 return s
if __name__=='__main__':(b/'defect.cpp').write_text(change(counts(base())))
