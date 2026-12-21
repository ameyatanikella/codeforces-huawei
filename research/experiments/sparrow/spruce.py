"""Fresh panels for testing new parameters. No official test information."""
from canyon import make
from generate import generate,Path,json
def grow():
 for key,seed,moving in [('spruce',13218531,True),('birch',12814912,False)]:
  cfg=make(seed,moving)
  for j,m in enumerate(cfg['profiles']):m['family']=key+str(1+j)
  p=Path(__file__).parent/(key+'.json')
  if p.exists():assert json.loads(p.read_text())==cfg
  else:
   with p.open('x')as out:out.write(json.dumps(cfg,indent=2)+'\n')
  if not (Path('bin/sparrow')/key/'manifest.json').exists():generate(cfg,seed,3,'bin/sparrow/'+key,6)
if __name__=='__main__':grow()
