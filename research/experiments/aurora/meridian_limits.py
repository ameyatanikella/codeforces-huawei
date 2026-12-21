"""Keep both sides separate. Release checks have the same wall cutoff
and inputs as the archived Summit controls but ran in a later batch."""
from compare_seeds import rows,seeds
import statistics as st, csv
from pathlib import Path
from collections import defaultdict
import sys
arm=sys.argv[1] if len(sys.argv)>1 else 'meridian'
d=Path(__file__).parent
with (d/(arm+'_limits.csv')).open('w',newline='')as f:
 w=csv.writer(f)
 w.writerow('panel threshold side instances comparisons mean_delta worst_seed_delta min_delta mean_abs_repeat_difference'.split())
 for test,c,meta in [(arm+'_cliffs','pairlimits','slices'),(arm+'_density','pairdensity','edges2')]:
  labels={r['case']:r for r in csv.DictReader((d/(meta+'.csv')).open())}
  pairs=defaultdict(list)
  x,y=rows(test)[arm],rows(c)
  assert set(x)==set(y['summit'])==set(y['repeat'])
  for k in sorted({k for k,_ in x}):
   v=labels[k]
   side=int(v['side'])if 'side'in v else (int(k[1:])-1)%2
   tag=v['kind']if v['kind']!='size'else v['location']
   a,b,z=[[fn[k,s]for s in seeds]for fn in (x,y['summit'],y['repeat'])]
   assert min(a+b+z)>0
   raw=[i-(j+l)*.5 for i,j,l in zip(a,b,z)]
   pairs[tag,side].append([st.mean(raw),min(a)-.5*(min(b)+min(z)),min(raw),st.mean(abs(i-j)for i,j in zip(b,z))])
  for (name,side),r in sorted(pairs.items()):
   val=[min(q) if i==2 else st.mean(q) for i,q in enumerate(zip(*r))]
   w.writerow([test,name,side,len(r),len(r)*4,*[round(v,6)for v in val]])
