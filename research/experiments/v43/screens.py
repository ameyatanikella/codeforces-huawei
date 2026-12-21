"""Summarize design screens, retaining a single paired control for each solver."""
from collections import defaultdict
from statistics import mean
from pathlib import Path
import csv,sys
p=Path('research/results/v43')
arms={
 'diversify':'orig v36d pop two four price light anchor',
 'open':'orig v36d disabled parcel equal wide relay group',
 'assign':'orig v36d price light entropy bids warm relay',
 'balance':'orig v36d price entropy bids balance broad sharp'}
d=defaultdict(dict)
for tag in arms:
 names=arms[tag].split()
 samples=defaultdict(dict)
 rows=list(csv.DictReader(open(p/(tag+'.csv'))))
 keys=list(dict.fromkeys(r['arm'] for r in rows))
 assert len(keys)==len(names)
 for r in rows:
  assert int(r['status'])==0
  name=r['name']; a=names[keys.index(r['arm'])]
  assert a not in samples[name]
  samples[name][a]=float(r['score'])
 print(tag,len(samples),'cases,',len(rows),'valid. Columns are arm, total, changes over v38 and v36d, W/L/T over v38, change without largest positive case (original weights).')
 for a in names:
  q=[r[a] for r in samples.values()]
  delta=[r[a]-r['orig'] for r in samples.values()]
  over=[r[a]-r['v36d'] for r in samples.values()]
  print(a,f'{25*mean(q):.4f} {25*mean(delta):+.4f} {25*mean(over):+.4f}',*(sum((z>0)-(z<0)==u for z in delta) for u in [1,-1,0]),f'{(sum(delta)-max(delta))*25/len(delta):+.4f}')
  if a not in ('orig','v36d'):
   for k,r in samples.items():
    assert k not in d[a];d[a][k]=(r[a]-r['orig'],r[a]-r['v36d'])
print('Disjoint siblings per configuration. These are selection results.')
for a,q in d.items():
 x,y=zip(*q.values())
 print(a,len(x),f'{25*mean(x):+.4f} {25*mean(y):+.4f}')
