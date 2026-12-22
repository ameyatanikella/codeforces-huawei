from pathlib import Path
from collections import defaultdict
import csv
d=Path(__file__).parent
rows=defaultdict(dict)
for r in csv.DictReader(open('research/results/official_results.csv')):
 try:rows[r['version']][int(r['test'])]=float(r['points'])
 except ValueError:pass
rows={k:v for k,v in rows.items() if len(v)==25 and min(v.values())>0 and set(v)==set(range(1,26))}
def key(name):return 'memo915'+name+'_g23'
new=[key(k) for k in ('policy','recall','meeting') if key(k) in rows]
ref=rows[key('crowd')]
before={i:max(v[i] for k,v in rows.items() if k not in new) for i in ref}
after={i:max(v[i] for v in rows.values()) for i in ref}
print('complete protocols',len(rows),'hindsight sums',sum(before.values()),sum(after.values()))
print('arm wins ties losses strongest delta worst delta improved test records')
for k in new:
 v=rows[k]
 dif=[v[i]-ref[i] for i in ref]
 print(k,sum(x>0 for x in dif),dif.count(0),sum(x<0 for x in dif),round(max(dif),5),round(min(dif),5),sum(v[i]>before[i] for i in ref))
print('new runs plus Crowd hindsight',sum(max([ref[i]]+[rows[k][i] for k in new]) for i in ref))
