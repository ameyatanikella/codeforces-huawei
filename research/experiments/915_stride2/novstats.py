import csv,statistics as st
from pathlib import Path
d=Path(__file__).parent
data={}
for r in csv.DictReader(open(d/'novelty.csv')):
 data.setdefault(r['case'],{})[r['arm']]=r
for arm in ['novrank','novlean']:
 print(len(data),arm)
 for key in ['iters','accepted','distinct','edits','improvements','late']:
  a=[int(r[arm][key]) for r in data.values()]
  b=[int(r['novmemo'][key]) for r in data.values()]
  print(key,sum(a),sum(b),round(st.median(x/y for x,y in zip(a,b) if y),3))
