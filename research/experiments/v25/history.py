from pathlib import Path
import collections,csv,statistics as st,math
from decimal import Decimal as D
d=collections.defaultdict(dict)
for r in csv.DictReader(open('../../results/official_results.csv')):d[r['version']][int(r['test'])]=D(r['points'])
with open('official_standards.csv','w')as f:
 w=csv.writer(f);w.writerow(['version','reported_standard','case_count','total','delta_vs_v20'])
 for k,z in d.items():
  if k not in ('v20','v21','v22','v23','v24'):continue
  t=sum(z.values());w.writerow([k,'C++23',len(z),t,t-sum(d['v20'].values()) if len(z)==25 else ''])
for ref in ['v20','v23']:
 delta=[d['v24'][i]-d[ref][i]for i in range(1,26)]
 total=sum(delta)
 pos=sum(i for i in delta if i>0);top5=sum(sorted(delta)[-5:])
 print(ref,'net',total,'gross',pos,'top five',top5,'remaining losses',pos-total,'median',st.median(delta))
for i in sorted(range(1,26),key=lambda i:max(v.get(i,0)for v in d.values())-d['v24'][i],reverse=True)[:5]:
 print(i,max(v.get(i,0)for v in d.values())-d['v24'][i])
