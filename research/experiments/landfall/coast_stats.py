"""Locked model-family validation on an unseen set. Do not use as training data."""
from pathlib import Path
import hashlib,csv,json,statistics as st
from collections import defaultdict
from mixedbench import seeds
from compare_seeds import rows
p=Path(__file__).parent;b=Path('bin/stride')
g=json.loads((p/'coast100.json').read_text())['cases']
z=rows('coast_AB')
assert len(g)==100 and len(set(v['profile']for v in g))==25
assert all(len(t)==400 for t in z.values())
def h(f):return hashlib.sha256(f.read_bytes()).hexdigest()
for r in g:assert r['sha']==h(b/'coast100'/(r['id']+'.in'))
orig=(b/'coast_AB/cmd.txt').read_text().splitlines()
for key in orig[0].split()[4:]:
 name,src=key.split(':')
 assert name+' '+h(b/src) in orig
out=[]
with (p/'coast_deltas.csv').open('w',newline='')as f:
 w=csv.writer(f);w.writerow(['arm','case','family','mean','min','mean_delta','worst_delta',*seeds])
 for arm in ['tempo','eddy','estuary']:
  gp=defaultdict(list)
  for v in g:
   x,y=[[z[k][v['id'],i]for i in seeds]for k in (arm,'tempo')]
   assert min(x+y)>0
   row=[st.mean(x),min(x),st.mean(x)-st.mean(y),min(x)-min(y),*[a-b for a,b in zip(x,y)]]
   gp[v['profile']].append(row)
   w.writerow([arm,v['id'],v['profile'],*row])
  assert all(len(t)==4 for t in gp.values())
  t=[[st.mean(q)for q in zip(*a)] for a in gp.values()]
  m=list(map(sum,zip(*t)))
  err=5*2.064*st.stdev(a[2]for a in t)
  val=[arm,*[round(x,6)for x in [*m,m[2]-err,m[2]+err]],sum(q[2]>1e-8 for q in t),sum(q[2]<-1e-8 for q in t)]
  out.append(val);print(*val)
with (p/'coast_stats.csv').open('w',newline='')as f:
 w=csv.writer(f);w.writerow(['variant','mean25','minimum25','delta25','delta_worst25',*seeds,'lo95','hi95','wins','losses']);w.writerows(out)
