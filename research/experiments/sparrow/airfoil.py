"""Carry the same conditional sample through Dunlin, leaving all original
mechanisms, clock, and phase choices unchanged. Test a smaller state set."""
from flyover import *
from kagu import dunlin
from ship import safe
def full(m):
 source=dunlin()
 assert safe(source)==Path('research/sources/former_names/solver_dunlin.cpp').read_text()
 return specialize(bare(m,source),m)if m else bare(m,source)
if __name__=='__main__':
 assert safe(kagu())==Path('research/sources/former_names/solver_kagu.cpp').read_text()
 assert safe(make(1))==(b/'tody.cpp').read_text()
 for name in sys.argv[1:]:
  if name=='glidedun':
   save(name,full(None));continue
  m=dict(honeybird=1,waxeye=17)[name]
  z=full(m)
  if m==1:assert z.replace('limitR=.34','limitR=.50')==make(1)
  assert not (b/(name+'.cpp')).exists()
  squeeze(name,z,607,66800)
