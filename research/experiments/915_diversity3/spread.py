from pathlib import Path
import csv,sys,statistics as st
from collections import defaultdict
d=Path(__file__).parent
stats=defaultdict(list)
for panel in sys.argv[1:]:
 cases=defaultdict(dict)
 for r in csv.DictReader(open(d/(panel+'.csv'))):
  name,arm=r['case'],r['arm']
  route=list(map(int,(d/(panel+name+arm+'.out')).read_text().split()))
  cases[name][arm]=(float(r['points']),set(zip(route,route[1:])))
 for name,c in cases.items():
  x,a=c['memo'];y,b=c['repeat']
  sep=1-len(a&b)/len(a)
  for k,(score,r) in c.items():
   if k in ('memo','repeat'):continue
   dist=1-(len(r&a)+len(r&b))/(2*len(a))
   stats[k].append([dist,sep,dist-sep,score-(x+y)/2,max(0,score-max(x,y)),len(r-a-b)])
for arm,v in sorted(stats.items()):
 print(arm,len(v),*[round(st.mean(x)*scale,4) for x,scale in zip(zip(*v),[100,100,100,25,25,1])])
