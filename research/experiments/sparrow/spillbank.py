"""Adapt acceptance to the best feasible route valued at the current prices."""
from highwater import modify,kagu,sys,os,squeeze
from smallband import medium_gate
spec=dict(aracari=6145,guan=1,motacilla=1025)
def route(name):
 mode=spec[name]
 z=medium_gate(modify(kagu(),mode))
 for a,b in [('double point=(mode&4)?.28:(mode&8)?2.5:1.;','double point=1.;'),
 ('((mode&16)?.32:(mode&32)?.78:.56)', '.56'),
 ('mode&128?.95:mode&256?.24:.51','.51'),('if(!(mode&512))',''),
 ('(mode&1024)?0.:1.', '0.' if mode&1024 else '1.'),('rate=mode&1?exp(change):1.;','rate=exp(change);'),
 ('room=(mode&2)&&phase>0?scale*max(.15,2.25+5.*(1.-phase)+2.*(point-gap)):1.;',''),(',room=1.;',';')]:
  assert z.count(a)==1,(a,z.count(a))
  z=z.replace(a,b)
 return z
if __name__=='__main__':
 for name in sys.argv[1:]:
  z=route(name);print(name,len(z),spec[name])
  assert z.count('{')==z.count('}')and 'envs("MODE"'not in z
  if 'inspect'not in os.environ:squeeze(name,z,570,67500)
