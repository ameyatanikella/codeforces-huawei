from pathlib import Path
from collections import defaultdict,Counter
import subprocess,sys,os,csv,concurrent.futures as cf
root=Path(os.environ['D'])
d=defaultdict(list)
for g in ['seeds','limit','mem1','mem2','r1','ev1','trail1','snapshots','evt1']:
 for r in csv.DictReader(open(g+'.csv')):
  if not r['arm'].startswith('v27b'):continue
  v=r['file']
  d[v].append((float(r['points']),root/g/(v+'_'+r['arm']+'.out')))
base=root/'train36';base.mkdir(exist_ok=True)
def one(k):
 snap=root/'snapshots'/(k+'_snaps:ROUTE_RNG=51429.err')
 if not snap.is_file()or int(k.split('_N')[1])<120:return []
 inp=root/k.split('_')[0]/(k+'.in')
 o=base/(k+'.bin')
 run=subprocess.run([root/'collect',max(d[k])[1],snap,o],stdin=inp.open('rb'),text=True,capture_output=True,check=True)
 return [[k,*map(int,t.split())]for t in run.stdout.splitlines()]
with cf.ThreadPoolExecutor(6)as w,open('train.csv','w')as f:
 out=csv.writer(f);q=defaultdict(Counter)
 for rows in w.map(one,sorted(d)):
  out.writerows(rows)
  for k,z,a,*r in rows:q[z,a].update(dict(enumerate(r)))
for k,c in sorted(q.items()):print(*k,c[0],*(round(c[i]/c[0],3)for i in range(1,5)))
