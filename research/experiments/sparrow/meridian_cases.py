from canyon import make
from generate import generate,Path,json
def grow():
 for key,seed,moving in [('inlet',43908435,True),('foothill',79444041,False),
                         ('islet',98507331,False),('meadow',13144736,True)]:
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
