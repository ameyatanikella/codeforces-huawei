import statistics as st,csv,sys
from collections import defaultdict
from pathlib import Path
d=Path(__file__).parent
out=defaultdict(list)
for key in sys.argv[1:]:
 data=defaultdict(dict)
 for r in csv.DictReader(open(d/(key+'.csv'))):data[r['case']][r['arm']]=r
 for k,r in data.items():
  a,b=[float(r[t]['points']) for t in ('memo','repeat')]
  top=max(float(x['points']) for x in r.values())
  out[k[:3]].append([(a+b)*.5,abs(a-b),top-(a+b)*.5,float(r['memo']['iters'])/1e6,float(r['memo']['separation']),float(r['memo']['count'])])
for name,v in sorted(out.items(),key=lambda z:-st.mean(r[2] for r in z[1])):
 print(name,*[round(st.mean(a),4) for a in zip(*v)])
