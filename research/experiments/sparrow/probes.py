import sys,csv,statistics as st,collections,re
from pathlib import Path
d=Path(__file__).parent
for tag in sys.argv[1:]:
 a=collections.defaultdict(list)
 for row in csv.DictReader((d/(tag+'.csv')).open()):
  a[row['arm']].append((float(row['delta']),*map(float,re.findall(r'\b\d+\b',row['stats']))))
 print(tag,'n pts/25 SE W records')
 for k,v in sorted(a.items(),key=lambda t:-st.mean(z[0] for z in t[1])):
  if len(v)<2:continue
  q=[z[0] for z in v]
  print(k,len(v),'%.4f %.4f %d'%(st.mean(q)*25,st.stdev(q)*25/len(q)**.5,sum(x>1e-6 for x in q)),*[round(st.mean(m),1) for m in list(zip(*v))[1:]])
