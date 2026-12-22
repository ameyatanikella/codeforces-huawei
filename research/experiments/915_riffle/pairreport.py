from pathlib import Path
import csv,sys
for file in sys.argv[1:]:
 x=list(csv.DictReader(open(Path(__file__).parent/(file+'.csv'))))
 for arm in sorted({q['arm'] for q in x}):
  v=[(float(q['band']),float(q['new'])) for q in x if q['arm']==arm]
  print(arm,len(v),*[round(sum(z),5) for z in zip(*v)],sum(y>0 for b,y in v),sum(y>b for b,y in v))
