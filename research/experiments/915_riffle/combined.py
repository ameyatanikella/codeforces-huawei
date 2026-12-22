import csv,statistics as st
from pathlib import Path
d=Path(__file__).parent
r={}
for f,x in [(f,r) for f in ('nominal','longrun') for r in csv.DictReader(open(d/(f+'.csv')))]:
 r.setdefault(f+x['case'],{})[x['arm']]=float(x['points']),float(x['seconds'])
for a in ('crowd','remap','rethread'):
 v=[y[a][0]-y['crowd'][0] for y in r.values()]
 t=[y[a][1] for y in r.values()]
 print(a,len(v),sum(x>0 for x in v),v.count(0),*[round(y,4) for y in (25*st.mean(v),25*st.stdev(v)/len(v)**.5,st.median(t),max(t))])
