"""Test a conditional method choice by withholding entire generators.
Only statistics directly computed from an instance enter the regressions.
No official tests, scores, timings, or IDs are read.
"""
from pathlib import Path
from collections import defaultdict
from math import log,log1p,sqrt
from functools import lru_cache
import statistics as st,sys,csv
d=Path(__file__).parent;b=Path('bin/sparrow')
labs='ibis ruff vireo auk'.split()
features='size density width fixed slack tokens quality gainSpread riskSpread'.split()
def mean(rows):return [st.mean(q) for q in zip(*rows)]
@lru_cache(None)
def data(folder,case):
 path=b/folder/(case+'.in')
 with path.open('rb')as f:
  n,lo,cash=map(int,f.readline().split())
  jobs=[list(map(float,f.readline().split()))for _ in range(n)]
  gain=[];risk=[]
  for buf in (gain,risk):
   for j in range(n):
    line=f.readline()
    if j in (0,n//5,2*n//5,3*n//5,4*n//5):buf.extend(map(float,line.split()))
  m=int(f.readline())
  for j in range(m):f.readline()
  w=[list(map(int,f.readline().split()))for _ in range(n)]
  assert len(w[-1])==2
 q,o,p,r=map(sum,zip(*jobs));cost=lo*p+sum(row[1]*row[3]for row in jobs)+.5*(o*p-sum(row[1]*row[2]for row in jobs))
 return [n/500,log1p(m/n),st.mean(y-x for x,y in w)/n,sum(x==y for x,y in w)/n,log(cash/max(1.,cost)),o*p/cash,q/n,st.pstdev(gain),st.pstdev(risk)]

def load(tags):
 folder={}
 for p in d.glob('b*.sh'):
  for l in p.read_text().splitlines():
   if 'bench.py 'in l:
    a=l.split('bench.py ')[1].split()
    folder[a[0]]=a[1].split('/')[-1]
 groups=defaultdict(list);total=0
 for tag in tags:
  panel=folder[tag];scores=defaultdict(lambda:defaultdict(list))
  for row in csv.DictReader((d/(tag+'.csv')).open()):
   arm=row['name'].removesuffix(':r').removesuffix('_min')
   if arm not in labs:continue
   assert float(row['points'])>0
   scores[row['case']][arm].append(float(row['points']))
  assert len(scores)>=25 and all(len(v)==4 for v in scores.values()),tag
  for case,v in scores.items():
   total+=1;h=[25*st.mean(v[k])for k in labs];a,c,e,f=h
   response=[k-c for k in h]+[(e+f-a-c)/2,(c+f-a-e)/2,f-e-c+a]
   groups[panel,case[:3]].append(data(panel,case)+response)
 print(len(groups),'families',total,'complete comparisons')
 return {k:mean(rows)for k,rows in groups.items()}
def solve(m):
 for j in range(len(m)):
  m[j]=[x/m[j][j]for x in m[j]]
  for i in range(len(m)):
   if i!=j:m[i]=[x-m[i][j]*y for x,y in zip(m[i],m[j])]
 return [x[-1]for x in m]
def predict(src,dst):
 n=len(features)
 mu=mean(src)[:n];sd=[max(.00001,st.pstdev(u))for u in list(zip(*src))[:n]]
 def x(v):return [1.]+[min(2.5,max(-2.5,(a-m)/s))for a,m,s in zip(v,mu,sd)]
 design=[x(v)for v in src];tab=list(zip(*design))
 def one(j):
  y=[max(-1.4,min(1.4,t[n+j]))for t in src]
  m=[[st.mean(a*b for a,b in zip(u,v))+int(i==k and i>0)*.55 for k,v in enumerate(tab+[y])]for i,u in enumerate(tab)]
  return solve(m)
 cf=[one(j)for j in range(7)];intercept=mean(src)[n:n+4]
 for r in dst:
  z=x(r)
  yield r[n:],[sum(a*b for a,b in zip(z,row))for row in cf],intercept
def err(x):
 return '%+.4f (%.4f)'%(st.mean(x),st.stdev(x)/sqrt(len(x)))
def policy(q):
 folds=sorted(set(k[0]for k in q))
 obs=[]
 for g in folds:
  u=[v for k,v in q.items()if k[0]!=g];v=[v for k,v in q.items()if k[0]==g]
  p=list(predict(u,v));obs.extend(p)
  print('%-8s'%g,*['%+.3f'%a for a in mean(v)[len(features):]])
 def pick(z):return max(range(4),key=z.__getitem__)
 selection=[r[pick(c)]for r,c,h in obs]
 fixed=[r[pick(h)]for r,c,h in obs]
 print('held out overall versus Ruff')
 for k,s in enumerate(labs+['schedule','placement','interaction']):
  print('%12s'%s,err([r[k]for r,c,h in obs]))
 print('predicted',err(selection),'mean only',err(fixed),'difference',err([x-y for x,y in zip(selection,fixed)]))
 for k in (4,5):
  print(['schedule','placement'][k-4],'correct sign %.1f%%'%(100*st.mean(r[k]*c[k]>0 for r,c,h in obs if abs(r[k])>1e-6)))
if __name__=='__main__':policy(load(sys.argv[1:]))
