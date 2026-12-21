from pathlib import Path
import csv,sys,statistics as st,os,collections as co
root=Path(os.environ['D'])
d=co.defaultdict(list)
cases=co.defaultdict(dict)
def load(k):return list(map(int,k.read_text().split()))
def Y(p):return dict(zip(p,p[1:]+[0]))
def E(p):return set(Y(p).items())
def gaps(p,x):
 a,b=E(p),E(x)
 r={i:j for j,i in enumerate(p)}
 return [len(a-b),st.mean(abs(r[i]-j)for j,i in enumerate(x))]
for r in csv.DictReader(open('snapshots.csv')):
 k=r['file'];n=int(k.split('_N')[-1])
 if r['arm']!='v27b' or n<210:continue
 snap=root/'snapshots'/(k+'_snaps:ROUTE_RNG=51429.err')
 ans=load(root/'snapshots'/(k+'_snaps:ROUTE_RNG=51429.out'))
 ref=load(root/'snapshots'/(k+'_v27b.out'))
 if len(E(ans)-E(ref))<6:continue
 rows=[list(map(int,line.split()[3:]))for line in snap.read_text().splitlines()if line.startswith('SLICE ')]
 eg=E(rows[0]);s=E(ref)-E(ans);remain=eg
 for i,p in enumerate(rows):
  e=E(p);fr=Y(p)
  same=e&E(ref)&E(ans)
  block=remain&e
  missed=block-E(ans)
  contention=block-E(ref)
  d[i].append([n,*gaps(p,ans),*gaps(p,ref),len(same),len(block),len(missed),len(contention),len(missed&contention),len(e&s),len(s)])
  remain=block
for i,v in sorted(d.items()):
 print(i,len(v),'N, diff me, distance, diff ref, distance, same, always, lost, disagree, both, other-final, other-only',*[round(st.mean(z),2)for z in zip(*v)])
