"""Audit the placement model's gap costs without using solver data structures."""
from pathlib import Path
import os,sys
base=Path('../research_v20/bench_shadow_holdout')
orders=Path(sys.argv[1]) if len(sys.argv)>1 else Path(os.environ['BINDIR'])/'ordersC'
checks=0
for src in sorted(base.glob('*.in')):
 with src.open() as fp:
  it=(x for line in fp for x in line.split())
  n,L,B=map(int,[next(it)for _ in range(3)])
  a=[tuple(int(next(it)) if k else float(next(it)) for k in range(4))for _ in range(n)]
 O=[z[1] for z in a];P=[z[2]for z in a]
 order=[int(s)-1 for s in (orders/(src.stem+'_v33c.out')).read_text().split()]
 po=[0];pp=[0]
 for x in order:po.append(po[-1]+O[x]);pp.append(pp[-1]+P[x])
 for i,u in enumerate(order):
  # Move u from its original position to gap zero, then sweep back.
  d=sum(O[u]*P[v]-P[u]*O[v]for v in order[:i])
  start=P[u]*po[i]-O[u]*pp[i]
  for k in range(n+1):
   assert d==P[u]*po[k]-O[u]*pp[k]-start
   checks+=1
   if k<n:
    v=order[k]
    d+=O[v]*P[u]-P[v]*O[u]
print(checks,'exact gap costs on saved v33c orders, including endpoint and self gaps')
