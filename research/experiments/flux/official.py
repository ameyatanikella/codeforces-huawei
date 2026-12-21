from pathlib import Path
from decimal import Decimal as D
from collections import defaultdict
import csv
f=Path(__file__).parent
data=[x.split()for x in (f/'reported.txt').read_text().splitlines()]
rows=defaultdict(dict)
for x in csv.DictReader(open('research/results/official_results.csv')):rows[x['version']][int(x['test'])]=D(x['points'])
p={k+1:D(q[-1])for k,q in enumerate(data)}
print('reported sum',sum(p.values()))
for k in ['v38_original_g23','v38_original_g23_r2','v38_original_g23_r3','v39b_g23','v39c_g23']:
 if len(rows[k])!=25:continue
 dif=[(p[t]-v,t)for t,v in rows[k].items()]
 print(k,sum(rows[k].values()),sum(p.values())-sum(rows[k].values()),[(n,round(float(v),4))for v,n in sorted(dif)[:5]])
