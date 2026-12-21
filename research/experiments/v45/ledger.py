"""Read-only target and hindsight check."""
import csv,decimal
from pathlib import Path
D=decimal.Decimal
r={}
for row in csv.DictReader(open('research/results/official_results.csv')):
 p=r.setdefault(row['version'],{});i=int(row['test'])
 assert i not in p
 p[i]=D(row['points'])
s=r['v38_original_g23'];assert len(s)==25
display=sum(x.quantize(D('.001'),rounding=decimal.ROUND_HALF_UP)for x in s.values())
best=sum(max(v.get(i,0)for v in r.values())for i in s)
print(len(r),'reported runs. v38 raw',sum(s.values()),'displayed',display)
print('Gap',915-display,'mean',(915-display)/25,'per-case record sum',best,'gap after perfect selection',915-best)
