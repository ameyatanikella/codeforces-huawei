import csv,statistics as st
from collections import defaultdict
from pathlib import Path
d=Path(__file__).parent
vs=defaultdict(list)
for f in sorted(d.glob('*.csv')):
 a=defaultdict(dict)
 for row in csv.DictReader(f.open()):
  if 'case' not in row:break
  if row['rep']=='3':continue
  a[row['arm']][int(row['case'])]=float(row['score'])
 if not a or 'undertow' not in a or any(len(v)!=25 for v in a.values()):continue
 for x,v in a.items():
  if x=='undertow':continue
  vs[x].extend(v[k]-a['undertow'][k] for k in v)
for x in sorted(vs,key=lambda x:-st.mean(vs[x])):
 v=vs[x]
 print('%12s %3d mean %+.3f SE %.3f trimmed %+.3f W/L %d/%d'%(x,len(v),st.mean(v)*25,st.stdev(v)*25/len(v)**.5,st.mean(sorted(v)[1:-1])*25,sum(y>1e-8 for y in v),sum(y< -1e-8 for y in v)))
