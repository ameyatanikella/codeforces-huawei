import statistics as st,csv
from pathlib import Path
from collections import defaultdict
p=Path(__file__).parent
def load(name):
 r=defaultdict(dict)
 for q in csv.DictReader((p/(name+'.csv')).open()):
  assert 0<=int(q['cost'])<=int(q['budget'])
  r[q['arm']][q['case'],int(q['seed'])]=float(q['points'])
 return r
with (p/'threshold_summary.csv').open('w',newline='')as f:
 w=csv.writer(f);w.writerow('suite kind side arm measurements mean_delta se_delta min_seed_delta mean_repeat_dist'.split())
 for tag,desc in [('cliffpack','slices'),('edgescheck','edges2')]:
  labels={r['case']:r for r in csv.DictReader((p/(desc+'.csv')).open())}
  data=load(tag)
  if tag=='cliffpack':
   other=load('bounds')
   for k in ['summit','repeat']:data[k]=other[k]
  for arm,y in data.items():
   if arm in ['summit','repeat']:continue
   z=defaultdict(list)
   for (k,i),val in y.items():
    info=labels[k];fields=info['kind'],info.get('location',info.get('side'))
    a,b=[data[ref][k,i]for ref in ['summit','repeat']]
    z[fields].append((val-(a+b)*.5,abs(a-b)))
   for (kind,side),v in z.items():
    x=[q[0]for q in v]
    row=[tag,kind,side,arm,len(v),round(st.mean(x),6),round(st.stdev(x)/len(x)**.5,6),round(min(x),6),round(st.mean(v[1]for v in v),6)]
    w.writerow(row)
    if arm=='compass':print(*row)
