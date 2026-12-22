import csv,statistics as st
from collections import defaultdict
from pathlib import Path
d=Path(__file__).parent
a=defaultdict(dict)
for r in csv.DictReader(open('research/results/official_results.csv')):
 try:a[r['version']][int(r['test'])]=float(r['points'])
 except (KeyError,ValueError):pass
a={k:v for k,v in a.items() if set(v)==set(range(1,26)) and min(v.values())>0}
r=[v for k,v in a.items() if k.startswith('memo915')]
q=[a['memo915'+k+'_g23'] for k in ('nearest','crowd','splice','loop','toggle') if 'memo915'+k+'_g23' in a]
for g in [q,r,list(a.values())]:
 print(len(g),round(max(map(lambda v:sum(v.values()),g)),4),round(sum(max(v[i] for v in g) for i in range(1,26)),4))
