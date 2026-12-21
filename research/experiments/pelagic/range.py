from pathlib import Path
import csv,statistics as st
from collections import defaultdict
rows=defaultdict(dict)
for r in csv.DictReader(open('research/results/official_results.csv')):
 rows[r['version']][int(r['test'])]=float(r['points'])
keep={n:v for n,v in rows.items() if len(v)==25 and sum(v.values())>=912.5}
print('runs',len(keep),'mean',st.mean(sum(v.values()) for v in keep.values()),'std',st.stdev(sum(v.values()) for v in keep.values()))
tot=0
for i in sorted(range(1,26),key=lambda i:-st.stdev(v[i] for v in keep.values())):
 a=[v[i] for v in keep.values()]
 print(i,round(st.stdev(a),4),round(max(a)-rows['undertow_g23'][i],4),max(keep,key=lambda n:keep[n][i]))
 tot+=max(a)
print('total oracle',tot)
