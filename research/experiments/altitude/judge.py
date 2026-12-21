from collections import defaultdict
from decimal import Decimal as D
import csv,statistics as st
from pathlib import Path
ledger=Path('research/results/official_results.csv')
d=Path(__file__).parent
scores=defaultdict(dict)
def parse(a):return int(a[0]),(D(a[-1]),int(a[1]),int(a[2]))
for a in list(csv.reader(ledger.open()))[1:]:
 i,v=parse(a[1:]);scores[a[0]][i]=v
new=dict(parse(a)for a in csv.reader((d/'latest.csv').open()))
ref=scores['v39b_g23']
assert len(new)==len(ref)==25
def total(z):return sum(v[0]for v in z.values())
print('matching new', [k for k,r in scores.items() if r==new])
for r in [ref,new,scores['v38_original_g23']]:
 print(total(r),D('913.9')-total(r),sum(v[1] for v in r.values()),max(v[1] for v in r.values()),max(v[2] for v in r.values()))
ds={i:new[i][0]-ref[i][0]for i in new}
print('new-ref',sum(ds.values()),'W/L/T',*[sum((v>0)-(v<0)==k for v in ds.values()) for k in [1,-1,0]])
s=[3,10,23]
print('3/10/23',sum(ds[i] for i in s),sum(ds[i] for i in s)/sum(ds.values()))
print('sorted',[(k,round(float(v),4)) for k,v in sorted(ds.items(),key=lambda p:p[1])])
print('all runs',len(scores),'best per case sum',sum(max(r[i][0] for r in scores.values() if i in r) for i in new))
print('vs v38',total(new)-total(scores['v38_original_g23']))
for i in s+[13,16,19]:
 print(i,'top',max((r[i][0],n) for n,r in scores.items() if i in r),'v38',scores['v38_original_g23'][i],'v39b',ref[i],'new',new[i])
