"""Exercise every new size and the boundary conditions of the finish."""
from generate import models,generate
import random,json
from pathlib import Path
if __name__=="__main__":
 cfg=models()
 sizes=list(range(25,50))
 random.Random(18467683).shuffle(sizes)
 assert len(cfg['profiles'])==25
 for s,n in zip(cfg['profiles'],sizes):
  s['n']=n
  s['params']['ncl']=min(n//3,s['params']['ncl'])
  s['params']['edges']=min(6,s['params']['edges'])
 path=Path('bin/sparrow/bandMedium2')
 if not path.exists():generate(cfg,18467683,3,str(path),5)
 assert len(list(path.glob('*.in')))==75
 assert set(int(f.read_text().split()[0])for f in path.glob('*.in'))==set(range(25,50))
