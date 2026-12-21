from collections import defaultdict
from pathlib import Path
import csv,statistics as st
base=Path('bin/cf_local/runs')
data={}
for tag in ['quarry100','contrast100']:
 rows=list(csv.DictReader((base/tag/'scores.csv').open()))
 assert len(rows)==600
 cases=defaultdict(dict)
 for r in rows:
  assert r['status']=='OK' and int(r['valid']) and not int(r['expired'])
  cases[r['input_sha']][r['arm']]=float(r['points'])
 assert len(cases)==100 and not set(data)&set(cases)
 assert all(len(x)==6 for x in cases.values())
 data.update(cases)
for key in ['v36c','v36d','strata36']:
 v=[x[key]-(x['v38_original']+x['repeat38'])/2 for x in data.values()]
 print(key,'paired comparison on 200 distinct inputs, scaled per 25','%+.5f SE %.5f'%(25*st.mean(v),25*st.stdev(v)/len(v)**.5))
