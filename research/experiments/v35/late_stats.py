import os,sys,statistics as st,csv,collections as co
from pathlib import Path
d=Path(os.environ['D'],sys.argv[1]);r=co.defaultdict(list)
for x in csv.DictReader(open(sys.argv[1]+'.csv')):
 if x['arm'].startswith('late'):
  y=(d/(x['file']+'_'+x['arm']+'.err')).read_text().strip()
  if y:r[x['arm']].append([*map(float,y.split())])
for tag,vals in r.items():
 print(tag,len(vals),'calls paths records direct pre-to-post/25',*[round(sum(t) if i<3 else 25*st.mean(t),5) for i,t in enumerate(zip(*vals))], 'cases improved',sum(v[-1]>1e-7 for v in vals))
