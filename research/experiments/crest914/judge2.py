import csv,decimal,collections
from pathlib import Path
D=decimal.Decimal
d=Path(__file__).resolve().parent
records=collections.defaultdict(dict)
for row in csv.DictReader(Path('research/results/official_results.csv').open()):
 records[row['version']][int(row['test'])]=D(row['points'])
keys=['undertow_g23','recurve914_g23','price914_g23']
base,a,b=[records[x] for x in keys]
assert all(len(x)==25 for x in (base,a,b))
with (d/'judge2.csv').open('w') as f:
 w=csv.writer(f);w.writerow(['case',*keys,'recurve914_change','price914_change','best_change'])
 for i in range(1,26):
  w.writerow([i,base[i],a[i],b[i],a[i]-base[i],b[i]-base[i],max(a[i],b[i],base[i])-base[i]])
for k in keys:
 h=records[k]
 print(k,sum(round(x,3)for x in h.values()),sum(h[i]>base[i]for i in h),sum(h[i]<base[i]for i in h),sum(h[i]-base[i]for i in (10,23)))
print('per-case maximum for three trials',sum(round(max(base[i],a[i],b[i]),3)for i in base))
