import csv,statistics as st
from pathlib import Path
d=Path(__file__).parent
r={}
for x in csv.DictReader(open(d/'fastpair.csv')):
 r.setdefault(x['case'],{})[x['arm']]=float(x['points']),float(x['seconds'])
for a in ('crowd','earlyexit','rotatecuts'):
 v=[y[a][0]-y['crowd'][0] for y in r.values()]
 t=[y[a][1] for y in r.values()]
 print(a,len(v),sum(x>0 for x in v),v.count(0),*[round(y,4) for y in (25*st.mean(v),25*st.stdev(v)/len(v)**.5,st.median(t),max(t))])
