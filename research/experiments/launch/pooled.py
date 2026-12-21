from pathlib import Path
import statistics as st, math,csv,sys
from collections import defaultdict
data=defaultdict(dict);profiles=defaultdict(list)
for tag in sys.argv[1:]:
 rows=list(csv.DictReader((Path('bin/cf_local/runs')/tag/'scores.csv').open()))
 assert len(rows)>=400 and all(r['status']=='OK' for r in rows)
 keys={r['input_sha'] for r in rows}
 assert len(keys)==100 and not keys.intersection(data.keys())
 for r in rows:
  key=r['input_sha']
  data[key][r['arm']]=float(r['points'])
  if r['arm']=='helix':profiles[r['profile']].append(key)
print(len(data),'unique inputs',len(profiles),'profiles')
for arm in ('v38_original','repeat38','v36d','helix','v39b'):
 def diff(row):return row[arm]-(row['v38_original']+row['repeat38'])*.5
 z=[diff(r) for r in data.values() if arm in r]
 group=[st.mean(diff(data[k]) for k in ks if arm in data[k])for ks in profiles.values()]
 print(arm,len(z),'mean %.6f, diff %+.6f, SE %.6f, profile SE %.6f'%(25*st.mean(r[arm]for r in data.values()if arm in r),25*st.mean(z),25*st.stdev(z)/len(z)**.5,5*st.stdev(group)),sum(t>1.e-9 for t in z),sum(t< -1.e-9 for t in z),sum(abs(t)<=1.e-9 for t in z))
