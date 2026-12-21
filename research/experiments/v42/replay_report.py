import csv, statistics as st
from collections import defaultdict
from pathlib import Path
data=Path('research/results/v42')
for tag in ('finish_scan','band_scan'):
    rows=list(csv.DictReader((data/(tag+'.csv')).open()))
    assert len(rows)==600
    groups=defaultdict(list)
    for x in rows:
        d=float(x['delta'])
        assert abs(float(x['after'])-float(x['before'])-d)<1e-9 and d>=0
        groups[x['mode'],x['arm']].append(x)
    for group,items in sorted(groups.items()):
        assert len({t['name'] for t in items})==len(items)==100
        d=[float(t['delta']) for t in items]
        print(tag,*group,'wins',sum(t>0 for t in d),'change per 25',round(st.mean(d)*25,6),'maximum change',round(max(d),6),'mean ms',round(st.mean(float(t['seconds']) for t in items)*1000,2))
