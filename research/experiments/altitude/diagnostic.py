import csv,statistics as st,collections
from pathlib import Path
r=collections.defaultdict(dict)
for x in csv.DictReader(open('bin/altitude/check/scores.csv')): r[x['file']][x['arm']]=float(x['points'])
print('Units: paired points per case ± standard error, twelve inputs, three seeds')
for p in ['p03','p10','p23','']:
 for a,b in [('new','ref'),('newShort','new'),('refShort','ref'),('newShort','ref')]:
  v=[t[a]-t[b]for f,t in r.items() if f.startswith(p)]
  print('%3s %8s - %8s  %+.4f ± %.4f'%(p or 'all',a,b,st.mean(v),st.stdev(v)/len(v)**.5))
