from pathlib import Path
import csv,sys,os,collections as co,statistics as st
root=Path(os.environ['D']);d=co.defaultdict(list)
def succ(p):return dict(zip(p,p[1:]+[0]))
def getorder(p):return list(map(int,p.read_text().split()))
for r in csv.DictReader(open('snapshots.csv')):
 k=r['file'];n=int(k.split('_N')[-1])
 if r['arm']!='v27b' or n<210:continue
 ref=succ(getorder(root/'snapshots'/(k+'_v27b.out')))
 cand=succ(getorder(root/'snapshots'/(k+'_snaps:ROUTE_RNG=51429.out')))
 if sum(ref[j]!=cand[j]for j in cand)<6:continue
 snap=root/'snapshots'/(k+'_snaps:ROUTE_RNG=51429.err')
 rows=[succ(list(map(int,line.split()[3:])))for line in snap.read_text().splitlines()if line.startswith('SLICE ')]
 final=rows[-1]
 for u,v in final.items():
  history=[p[u]==v for p in rows[:-1]]
  h=sum(history)
  x=next((i for i,a in enumerate(history[::-1])if not a),6)
  d[x].append((int(cand[u]!=v),int(ref[u]!=v),h,int(cand[u]!=v and ref[u]!=v)))
total=list(map(sum,zip(*(v for a in d.values()for v in a))))
for j,z in sorted(d.items(),reverse=True):
 print(j,len(z),*[round(st.mean(c),4) for c in zip(*z)],*[round(sum(c)/t,4)for c,t in zip(zip(*z),total)])
