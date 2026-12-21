from canyon import make
from generate import generate,Path,json
def grow():
 for key,seed,moving in [('runoff',42398307,True),
       ('sandpit',43736260,False),
       ('forest',45074213,False),
       ('copse',46412166,True)]:
  cfg=make(seed,moving)
  for j,m in enumerate(cfg['profiles']):m['family']=key+str(1+j)
  p=Path(__file__).parent/(key+'.json')
  if p.exists():assert json.loads(p.read_text())==cfg
  else:
   with p.open('x')as out:out.write(json.dumps(cfg,indent=2)+'\n')
  dest=Path('bin/sparrow')/key
  if not (dest/'manifest.json').exists():generate(cfg,seed,3,str(dest),6)
  assert len(list(dest.glob('p*_s0*.in')))==75
if __name__=='__main__':grow()
