"""Estimate budget sensitivity against two timed repeats of the same source."""
from collections import defaultdict
from pathlib import Path
import csv,random,statistics,sys
f=Path('research/results/v38_reconnect')/((sys.argv[1] if len(sys.argv)>1 else 'repair_clock')+'.csv')
rows=defaultdict(dict)
for x in csv.DictReader(f.open()):
    assert int(x['status'])==0
    rows[(int(x['profile']),x['name'])][x['arm']]=float(x['score'])
assert len(rows)==50
for effect in ('repeat minus first', 'shorter minus mean of both full repeats'):
    d=defaultdict(list)
    for (group,name),r in rows.items():
        a,b,c=r['later'],r['later:ROUTE_TL=2.0'],r['later:ROUTE_TL=1.8']
        d[group].append(b-a if effect.startswith('repeat') else c-(a+b)/2)
    assert len(d)==25 and all(len(v)==2 for v in d.values())
    means=list(map(statistics.mean,d.values()))
    rand=random.Random(28581)
    boot=sorted(sum(rand.choices(means,k=25)) for _ in range(10000))
    print(effect, f'{sum(means):+.4f} [{boot[250]:+.4f}, {boot[9749]:+.4f}]')

