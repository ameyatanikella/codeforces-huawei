import os,sys,math,concurrent.futures as cf,csv,subprocess,statistics as st,collections as co
from pathlib import Path
d=Path(os.environ['D'])
def one(p):
 out=d/'stagecheck1'/(p.stem+'_v0assembly.out')
 q=subprocess.run([d/'caps',out],stdin=p.open('rb'),text=True,capture_output=True)
 assert q.returncode==0,(p,q.stderr)
 return [[p.stem]+list(map(float,l.split()))for l in q.stdout.splitlines()]
A=co.defaultdict(list)
with cf.ThreadPoolExecutor(6)as pool,open('caps1.csv','w')as f:
 w=csv.writer(f);w.writerow('file k t pts gap best arcGap matchGap orderCost hit'.split())
 for rows in pool.map(one,sorted(Path('../research_v20/bench_shadow_holdout').glob('*.in'))):
  for r in rows:w.writerow(r);A[tuple(r[1:3])].append(r[3:])
print('curvature step score gap bestgap time_error matching_error order_error overlap')
for k,v in sorted(A.items()):
 if k[1] in (0,8):print(*k,*[round(sum(s0)/(25 if i==6 else 1),4)for i,s0 in enumerate(zip(*v))])
