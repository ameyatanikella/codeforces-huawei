from canyon import make
from generate import generate,Path,json
def fresh():
 for key,seed,open0 in [('willow',1063517671,True),('aspen',1715621035,False)]:
  cfg=make(seed,open0)
  for j,m in enumerate(cfg['profiles']):m['family']=key+str(1+j)
  p=Path(__file__).parent/(key+'.json')
  if p.exists():assert json.loads(p.read_text())==cfg
  else:
   with p.open('x')as out:out.write(json.dumps(cfg,indent=2)+'\n')
  if not (Path('bin/sparrow')/key/'manifest.json').exists():generate(cfg,seed,3,'bin/sparrow/'+key,6)
if __name__=='__main__':fresh()
