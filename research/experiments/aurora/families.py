# Descriptive statistics for the development set only. Costs are bounded
# via forced pair ordering and a feasible witness, not guessed optima.
from pathlib import Path
import json,csv,math
def stats(f,r):
 a=f.read_text().splitlines()
 n,L,B=map(int,a[0].split())
 vec=[list(map(int,row.split()[1:]))for row in a[1:n+1]]
 lo,hi=zip(*(map(int,z.split())for z in a[-n:]))
 m=int(a[3*n+1])
 succ=[[]for _ in range(n)]
 for l in a[3*n+2:3*n+2+m]:
  i,j=map(int,l.split());succ[i-1].append(j-1)
 desc=[None]*n
 def after(i):
  if desc[i] is None:
   d=0
   for j in succ[i]:d|=after(j)|1<<j
   desc[i]=d
  return desc[i]
 low=sum(o*q+L*p for o,p,q in vec)
 for i,(o,p,q)in enumerate(vec):
  for j,(oo,pp,qq)in enumerate(vec[:i]):
   x,y=o*pp,oo*p
   low+=x if (after(i)>>j)&1 or hi[i]<=lo[j] else y if (after(j)>>i)&1 or hi[j]<=lo[i] else min(x,y)
 def q(z):
  z=sorted(z)
  return [round(z[int(t*(len(z)-1))],5)for t in [.1,.5,.9]]
 assert low<=r['anchors']<=B
 return [r['profile'],r['id'],r['seed'],n,m,round(m/n,5),*q([(y-x+1)/n for x,y in zip(lo,hi)]),*(v for start in [n+1,2*n+1]for v in q(float(t)for i,row in enumerate(a[start:start+n]) for j,t in enumerate(row.split()) if i!=j)),B,low,r['anchors'],round(B/r['anchors'],5),round(B/low,5)]
if __name__=='__main__':
 root=Path('bin/stride/dev50')
 x=json.loads((root/'manifest.json').read_text())['cases']
 y=json.loads(Path('bin/stride/blind50/manifest.json').read_text())['cases']
 assert all(len({r[k]for r in x+y})==100 for k in ['sha','seed'])
 with Path(__file__).with_name('dev_profiles.csv').open('w',newline='')as f:
  w=csv.writer(f);w.writerow('family id seed N M M_per_N width10 width50 width90 S10 S50 S90 R10 R50 R90 B cost_lb cost_ub B_over_min_lb B_over_min_ub'.split())
  for r in x:w.writerow(stats(root/(r['id']+'.in'),r))
