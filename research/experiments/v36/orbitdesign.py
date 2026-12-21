from orbitparams import *
import sys,random
name,tl,panels,pairs,seed=sys.argv[1:]
gen=random.Random(int(seed));n=len(names)
def arms0():
 out=['v20','v27b','vstar','stages','orbit:GRID='+'1'*n]
 for t in range(int(pairs)):
  code=[gen.choice([0,1,1,2]) for _ in range(n)]
  for c in [code,[2-i for i in code]]:out.append('orbit:GRID='+''.join(map(str,c)))
 assert len(out)==len(set(out))
 return out
p=Path('bench.py').read_text().replace('name,tl,panels,*other=sys.argv[1:]','other=[]').replace('order=arms.copy();','order=arms0();')
exec(p)
