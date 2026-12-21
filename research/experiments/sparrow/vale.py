"""Use newly sampled families for the out-of-panel comparison: the same
two generator designs, with no profile or witness selected from results."""
from generate import generate,Path,json
from heath import design as tight
from alpine import design as plants
panels={'vale':(tight,2048657211),'mesa':(plants,1348469703)}
def inputs():
 for name,(factory,seed) in panels.items():
  config=factory(seed)
  p=Path(__file__).parent/(name+'.json')
  if p.exists():assert json.loads(p.read_text())==config
  else:p.write_text(json.dumps(config,indent=2)+'\n')
  generate(config,seed,3,'bin/sparrow/'+name,6)
if __name__=='__main__':inputs()
