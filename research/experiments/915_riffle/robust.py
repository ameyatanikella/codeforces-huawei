import csv,sys,statistics as st
from collections import defaultdict
from pathlib import Path
d=Path(__file__).parent
group=defaultdict(dict)
name=sys.argv[1]
for key in sys.argv[2:]:
 for r in csv.DictReader(open(d/(key+'.csv'))):group[key,r['case']][r['arm']]=float(r['points'])
g=defaultdict(list)
for (_,f),r in group.items():
 if name in r:g[f[:3]].append(r[name]-(r['memo']+r['repeat'])/2)
v=sorted(st.mean(l) for l in g.values())
print(name,sum(map(len,g.values())),len(v),'full, drop best profile, trim both ends, median, min, max',*[round(x,4) for x in [25*st.mean(v),25*st.mean(v[:-1]),25*st.mean(v[2:-2]),st.median(v)*25,min(v),max(v)]])
