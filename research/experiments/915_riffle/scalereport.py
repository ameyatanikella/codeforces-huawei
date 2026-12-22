import csv,statistics as st
from pathlib import Path
d=Path(__file__).parent
r={}
for x in csv.DictReader(open(d/'scale.csv')):
 r.setdefault(x['case'],{})[float(x['arm'])]=[float(x[k]) for k in ('points','iters','coverage')]
for a in (1.025,2.05,4.1,8.2):
 v=[y[a][0]-y[2.05][0] for y in r.values()]
 t=[y[a][1]/y[2.05][1] for y in r.values() if y[2.05][1]]
 print(a,len(v),sum(x>0 for x in v),v.count(0),*[round(y,4) for y in (25*st.mean(v),25*st.stdev(v)/len(v)**.5,st.median(t))])
