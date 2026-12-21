"""Produce the per-case scorecard and check against the ledger."""
from decimal import Decimal as D
from pathlib import Path
import csv
out=Path('research/results/v45')
db={}
for x in csv.DictReader((out.parent/'official_results.csv').open()):
 v=db.setdefault(x['version'],{})
 i=int(x['test'])
 assert i not in v
 v[i]=D(x['points'])
r=db['v45_g23']
ref=db['v38_original_g23']
assert list(r)==list(ref)==list(range(1,26))
prior={i:max(a.get(i,D(0)) for label,a in db.items() if label!='v45_g23')for i in r}
with (out/'by_case.csv').open('w')as f:
 w=csv.writer(f)
 w.writerow('case v38_original_g23 v36d_g23 v36d_g20 v45_g23 delta_v38 delta_v36d_g23 prior_high delta_high'.split())
 for i in r:
  w.writerow([i,ref[i],db['v36d_g23'][i],db['v36d_g20'][i],r[i],r[i]-ref[i],r[i]-db['v36d_g23'][i],prior[i],r[i]-prior[i]])
delta={i:r[i]-ref[i]for i in r}
print('New individual highs',[(i,str(r[i]-prior[i]))for i in r if r[i]>prior[i]])
print('Largest losses',sorted(delta.items(),key=lambda t:t[1])[:4])
print('Largest gains',sorted(delta.items(),key=lambda t:-t[1])[:4])
print('Total against v38',sum(delta.values()))
