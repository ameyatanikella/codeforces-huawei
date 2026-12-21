from pathlib import Path
from statistics import mean,median
import csv,os,collections as co
base=Path(os.environ['D'])/'traces'
d=co.defaultdict(list)
for a in sorted(base.glob('*.log')):
 g=a.stem.split('_')[-1]
 for row in a.read_text().splitlines():
  v=row.split();l,r,rev,k=map(int,v[1:5]);gain=float(v[5])
  p=list(map(int,v[6:]));n=len(p)//2
  pl,pr=p[:n],p[n:]
  d0={u:i for i,u in enumerate(pl)};m=[d0[x]for x in pr]
  diff=[i for i in range(n)if m[i]!=i]
  edges={a+1:b for a,b in zip([-1]+m,m+[n]) if b!=a+1}
  trail=[]
  while edges:
   t=next(iter(edges));c=[]
   while t in edges:c.append(t);t=edges.pop(t)
   assert t==c[0]
   trail.append(c)
  # Number of prefix suborders that can complete.
  cuts={i for c in trail for i in c}
  nc=len(cuts)
  # Minimum rotations unbounded + caps.
  d[g].append([gain,len(trail),nc,max(map(len,trail)),sum(1 for c in trail if len(c)==2),int(len(trail)==1),int(len(trail)==1 and nc<=11),sum(1 for c in trail if c==sorted(c)),(nc-len(trail))//2])
for g,v in sorted(d.items()):
 print(g,len(v),'gain, cycles, cuts, largest, pairs, only1, only1<=11, sorted, rotations lower bound')
 for f in [mean,median]:print(*[round(f(x),4)for x in zip(*v)])
 print('n counts',sorted(co.Counter(t[1]for t in v).items()))
