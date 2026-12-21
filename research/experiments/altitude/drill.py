import csv,sys,statistics as st
from collections import defaultdict
from pathlib import Path
group=defaultdict(dict)
for p in sys.argv[1:]:
 for x in csv.DictReader(open('bin/cf_local/runs/'+p+'/scores.csv')):
  group[p,x['file']][x['arm']]=float(x['points'])
print('Differences in points per instance')
for k in ['altitude','updraft']:
 data=defaultdict(list)
 for (_,f),r in group.items():data[f[:3]].append(r[k]-(r['v38_original']+r['repeat38'])/2)
 vals=[(st.mean(t),f) for f,t in data.items()]
 print(k,'low/high',sorted(vals)[:3],sorted(vals)[-3:])
 for t in [True,False]:
  r=[v for v,f in vals if (f in ('p03','p10','p23'))==t]
  print('wide' if t else 'others',len(r),sum(r))
