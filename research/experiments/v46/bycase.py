from decimal import Decimal as D
import sys,csv
from pathlib import Path
k=sys.argv[1]
r={}
for row in csv.DictReader(open('research/results/official_results.csv')):
 v=row['version'];p=r.setdefault(v,{});i=int(row['test'])
 assert i not in p
 p[i]=D(row['points'])
ref='v38_original_g23';label=k+'_g23'
old=list(r)[:list(r).index(label)]
dest=Path('research/results')/k
with (dest/'by_case.csv').open('w') as f:
 w=csv.writer(f)
 w.writerow(['case',ref,'v36d_g23','v36d_g20',label,'delta_v38','delta_v36d_g23','prior_high','delta_high'])
 for i,t in r[label].items():
  prev=max(r[a].get(i,0)for a in old)
  w.writerow([i,r[ref][i],r['v36d_g23'][i],r['v36d_g20'][i],t,t-r[ref][i],t-r['v36d_g23'][i],prev,t-prev])
print('New highs:',[i for i,t in r[label].items() if t>max(r[a].get(i,0)for a in old)])
a=sorted((x-r[ref][i],i)for i,x in r[label].items());print(a[:3],a[-3:])
