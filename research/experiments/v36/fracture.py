"""Measures disagreement of strong orders, no search."""
import os,collections as co,csv,bisect,sys,statistics as st,itertools,math
from pathlib import Path
D=Path(os.environ['D'])
def lis(p):
 a=[]
 for x in p:
  i=bisect.bisect(a,x)
  if i==len(a):a.append(x)
  else:a[i]=x
 return len(p)-len(a)
def state(a,b):
 n=len(a)
 where=[0]*(n+1)
 for i,u in enumerate(a):where[u]=i
 q=[where[u]for u in b]
 shifts=[abs(i-j) for i,j in enumerate(q)]
 run=[x for i,x in enumerate(q)if not i or q[i-1]+1!=x]
 lengths=[];k=0;last=-1
 for i,x in enumerate(q):
  last=max(last,x)
  if last==i:
   if i>k:lengths.append(i+1-k)
   k=i+1
 cuts=sum(x>0 for x in shifts);over=[0]*(n+1);w=mx=0
 for i,x in enumerate(q):
  if i<x:over[i]+=1;over[x]-=1
 for x in over:w+=x;mx=max(mx,w)
 return [n,len(run)-1,cuts,lis(q),lis(run),mx,st.mean(shifts),max(shifts),len(lengths),sum(lengths),max(lengths,default=0),sum(l<=12 for l in lengths)]
def run(label,first,other):
 val=co.defaultdict(dict)
 for x in csv.DictReader(open(label+'.csv')):
  k=x['file'];a=x['arm']
  if a in (first,other):val[k][a]=float(x['points'])
 rows=[]
 for k,p in val.items():
  if first not in p or other not in p:continue
  f,g=p[first],p[other]
  if abs(g-f)<1.e-7:continue
  a,b=[[int(x)for x in (D/label/(k+'_'+u+'.out')).read_text().split()]for u in (first,other)]
  rows.append([k,abs(g-f),*state(a,b)])
 return rows
if __name__=='__main__':
 out=csv.writer(open('fracture.csv','w'));out.writerow('x case d n cuts shifted agent_free block_free open ave max separate gross large small'.split())
 for label,first,other in [('faster2','zoom','adjusted'),('coast1','vreef','vcurr'),('coast1','v27b','vcurr'),('stagecheck1','v27b','v0assembly'),('standard2','vcurr','vstar'),('fresh1','vsky','vstar'),('alter1','vsky','vstar')]:
  rows=run(label,first,other)
  for row in rows:out.writerow([label+'_'+first]+row)
  print(label,first,len(rows),*[round(st.median(z),3)for z in zip(*(r[1:]for r in rows))])
