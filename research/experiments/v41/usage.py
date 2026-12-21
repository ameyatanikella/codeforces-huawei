import csv,sys,statistics as st,collections
from pathlib import Path
for tag in sys.argv[1:]:
 rows=list(csv.DictReader(open('research/results/v41/'+tag+'.csv')))
 arms=list(dict.fromkeys(r['arm'] for r in rows))
 cases=collections.defaultdict(dict)
 for r in rows:cases[r['name']][r['arm']]=r
 print(tag,'arm calls different taken improving links/taken chain_ratio')
 for i,a in enumerate(arms):
  u=[];w=[]
  for n,c in cases.items():
   if a not in c or not c[a]['chains'] or not int(c[a]['chains']):continue
   p=Path('bin/v41_study')/tag/(n+'.'+str(i)+'.log')
   for line in p.read_text().splitlines():
    if line.startswith('weave '):u.append(list(map(int,line.split()[1:])))
   ctrl=next(t for t in arms if 'W_START=2' in t)
   w.append(int(c[a]['chains'])/int(c[ctrl]['chains']))
  if u:
   v=[st.mean(e) for e in zip(*u)]
   print(i,*(round(f,2) for f in v[:4]),round(v[4]/max(.001,v[2]),2),round(st.mean(w),3))
