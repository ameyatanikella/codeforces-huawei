import csv,math,os,statistics as st,collections as co
from pathlib import Path
import bisect
D=Path(os.environ["D"])
def trend(p):
 a=[]
 for x in p:
  i=bisect.bisect(a,x)
  if i==len(a):a.append(x)
  else:a[i]=x
 return len(p)-len(a)
def opportunity(q):
 a=next(i for i,x in enumerate(q)if i!=x);b=max(i for i,x in enumerate(q)if i!=x)+1
 p=[x-a for x in q[a:b]]
 l=len(p)
 blocks=[]
 for i,t in enumerate(p):
  if not i or p[i-1]+1!=t:blocks.append(t)
 # D_k is the convex hull of old and new positions for each displaced agent.
 open=[0]*l
 for i,x in enumerate(p):
  for z in range(min(i,x),max(i,x)):open[z]+=1
 return [l,len(blocks),trend(p),trend(blocks),max(open),sum(open)/l,max(abs(i-x)for i,x in enumerate(p))]
group=co.defaultdict(list)
with open('slidegate.csv','w')as f:
 w=csv.writer(f);w.writerow('file delta span pieces free jobs width mean widtharm'.split())
 for p in sorted((D/'traces').glob('*.log')):
  for l in p.read_text().splitlines():
   a=l.split()
   if not a or a[0]!='WIN':continue
   t=list(map(int,a[6:]));n=len(t)//2
   loc={x:i for i,x in enumerate(t[:n])}
   b=opportunity([loc[x]for x in t[n:]])
   w.writerow([p.stem,float(a[5])]+b);group[p.stem.split('_')[-1]].append(b)
for g,z in sorted(group.items()):
 print(g,len(z),'span pieces freed freed-pieces width mean-width max-displacement')
 for q in [.25,.5,.75,.9]:print(q,*[round(sorted(a)[int(q*len(a))],2)for a in zip(*z)])
