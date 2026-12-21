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
  links=sum(b!=a+1 for a,b in zip([-1]+m,m+[n]))
  dis=sum(abs(m[i]-i)for i in diff)
  lo,hi=diff[0],diff[-1]
  m=m[lo:hi+1]
  if rev:m=m[::-1]
  gaps=0;w=0;prev={}
  for i,t in enumerate(m):
   if t-1 in prev and t+1 in prev:gaps-=1
   elif t-1 not in prev and t+1 not in prev:gaps+=1
   prev[t]=1
   w=max(w,gaps)
  d[g].append([gain,hi-lo+1,len(diff),links,w,dis/len(diff),rev,max(abs(m[i-lo]-i)for i in diff)if not rev else max(abs(d0[pr[i]]-i)for i in diff)])
print('group count | mean gain, span, #moved, #broken, maxGaps, dist, reverse, maxD & medians')
for a,rows in d.items():
 print(a,len(rows),*[round(mean(y),4)for y in zip(*rows)],'|',*[round(median(y),3)for y in zip(*rows)])
