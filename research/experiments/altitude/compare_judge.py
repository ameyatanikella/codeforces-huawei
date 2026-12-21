from collections import defaultdict
import csv
from pathlib import Path
from decimal import Decimal as D
results=defaultdict(dict)
for t in csv.DictReader(open('research/results/official_results.csv')):
 results[t['version']][int(t['test'])]=(D(t['points']),int(t['time_ms']))
h=Path(__file__).parent
with open(h/'differences.csv','w')as f:
 w=csv.writer(f);w.writerow(['case','v38','v39b','v39b_ms','sundial','sundial_ms','sundial_minus_v39b','best_historical_points','best_label'])
 for i in range(1,26):
  a,b,c=[results[r][i]for r in ('v38_original_g23','v39b_g23','sundial_g23')]
  best=max((s[i][0],k) for k,s in results.items() if i in s)
  w.writerow([i,a[0],*b,*c,c[0]-b[0],*best])
for k in sorted(results):
 if k.startswith('v38_original_g23') or k in ('v39b_g23','sundial_g23'):
  d=results[k]
  print(k,len(d),sum(u[0] for u in d.values()),sum(D(x[0]).quantize(D('.001'))for x in d.values()))
