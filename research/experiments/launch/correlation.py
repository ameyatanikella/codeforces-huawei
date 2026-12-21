from collections import defaultdict
import csv,statistics as st
from pathlib import Path
trail=defaultdict(dict)
for name in ('duo100','starters100'):
 d=Path('bin/launch')/name
 for x in csv.DictReader((d/'scores.csv').open()):
  f,a=x['file'],x['arm']
  if a in ('v38','repeat','v36d'):continue
  lines=(d/(a+'_'+f+'.log')).read_text().splitlines()
  stages=[float(ln.split()[2]) for ln in lines if ln.startswith('track ')]
  if len(stages)!=10:continue
  trail[f][a]=(stages,float(x['points']))
print('single trajectories on two panels, require five logged arms, default to average on missing cases')
for j in range(11):
 rows=[];n=0
 for f,a in trail.items():
  if len(a)!=5:continue
  endpoints=[v for _,v in a.values()]
  at=[t[j] if j<10 else v for t,v in a.values()]
  high=max(at)
  delta=st.mean(v for x,v in zip(at,endpoints)if x==high)-st.mean(endpoints)
  rows.append(delta)
 print(j*10,len(rows),'%+.5f SE %.5f'%(25*sum(rows)/100,2.5*st.stdev(rows+[0.]*(100-len(rows)))))
