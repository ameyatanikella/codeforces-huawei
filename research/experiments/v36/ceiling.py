import itertools,collections as co,os,math,csv,statistics as st,sys
from pathlib import Path
base=Path('../research_v20/bench_shadow_holdout')
e=co.defaultdict(dict)
for name in ('checkpoint','longshh','follow1','standard1','long36')+tuple(sys.argv[1:]):
 if not Path(name+'.csv').exists():continue
 for r in csv.DictReader(open(name+'.csv')):
  if r['file'].startswith('shh') and r['valid']=='1':e[r['file']][name+':'+r['arm']]=r
print('id N edges/N widths fixed median eligible C/B G/N E/N v27mean v27max anymax room solver')
data=[]
for k,arms in sorted(e.items()):
 with open(base/(k+'.in'))as f:
  n,t,b=map(int,next(f).split())
  for _ in range(n*3):next(f)
  edges=int(next(f))
  for _ in range(edges):next(f)
  w=[list(map(int,next(f).split()))for _ in range(n)]
  middle=[sum(x<=j<=y for x,y in w)for j in range(1,n+1)]
 a=max(arms,key=lambda a:float(arms[a]['points']))
 r=arms[a]
 y=[float(r['points'])for a,r in arms.items()if a.endswith(':v27b') and r['tl']=='full']
 if not y:continue
 z=[st.mean(y),max(y),float(r['points'])];z+=[z[-1]-z[0]];data.append(z)
 print(k.split('_')[1],n,round(edges/n,1),int(st.mean(y-x for x,y in w)),sum(y==x for x,y in w),int(st.median(middle)),round(int(r['cost'])/b,3),round(float(r['G'])/n,1),round(float(r['E'])/n,3),*['%.3f'%v for v in z],a)
print('Total',*[round(sum(v),5)for v in zip(*data)])
