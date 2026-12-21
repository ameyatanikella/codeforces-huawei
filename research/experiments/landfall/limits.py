from compare_seeds import rows,seeds
import statistics as st, csv
from pathlib import Path
from collections import defaultdict
import sys
arm=sys.argv[1]
d=Path(__file__).parent
with (d/(arm+'_limits.csv')).open('w',newline='')as f:
 w=csv.writer(f)
 w.writerow('panel threshold side instances comparisons mean_delta worst_seed_delta min_delta'.split())
 for test,meta in [(arm+'_cliffs','slices'),(arm+'_density','edges2')]:
  labels={r['case']:r for r in csv.DictReader((d.parent/'aurora'/(meta+'.csv')).open())}
  pairs=defaultdict(list)
  q=rows(test)
  x,y=q[arm],q['tempo']
  assert set(x)==set(y)
  for k in sorted({k for k,_ in x}):
   v=labels[k]
   side=int(v['side'])if 'side'in v else (int(k[1:])-1)%2
   tag=v['kind']if v['kind']!='size'else v['location']
   a,b=[[fn[k,s]for s in seeds]for fn in (x,y)]
   assert min(a+b)>0
   raw=[i-j for i,j in zip(a,b)]
   pairs[tag,side].append([st.mean(raw),min(a)-min(b),min(raw)])
  for (name,side),r in sorted(pairs.items()):
   val=[min(q) if i==2 else st.mean(q) for i,q in enumerate(zip(*r))]
   w.writerow([test,name,side,len(r),len(r)*4,*[round(v,6)for v in val]])
for tag in (arm+'guard',arm+'_cliffs',arm+'_density'):
 z=[r for r in csv.DictReader((d/(tag+'.csv')).open()) if r['arm']==arm]
 assert all(0<=int(r['cost'])<=int(r['budget']) and float(r['points'])>0 for r in z)
 print(tag,len(z),'valid',max(float(r['time'])for r in z))
