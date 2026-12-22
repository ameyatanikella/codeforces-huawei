from collections import defaultdict
from pathlib import Path
import statistics as st, csv,random,sys
d=Path(__file__).parent
batch=defaultdict(dict)
for k in sys.argv[1:]:
 for r in csv.DictReader(open(d/(k+'.csv'))):
  batch[k,r['case']][r['arm']]=r
def links(k,f,a):
 l=(d/(k+f+a+'.out')).read_text().split()
 return set(zip(l,l[1:]))
arms=defaultdict(lambda:defaultdict(list))
for (k,f),v in batch.items():
 a,b=links(k,f,'memo'),links(k,f,'repeat')
 n=len(a);base=(float(v['memo']['points'])+float(v['repeat']['points']))/2
 for name,row in v.items():
  if name in ('memo','repeat'):continue
  c=links(k,f,name)
  value=float(row['points'])-base
  extra=(len(a&b)-.5*(len(a&c)+len(b&c)))/n
  arms[name][f[:3]].append((value,extra))
print('arm n score 95% low high distance pp 95% low high')
for name,p in arms.items():
 if sum(map(len,p.values()))<50:continue
 rnd=random.Random(173817)
 vals=[]
 for j,scale in enumerate((25,100)):
  data=[scale*st.mean(q[j] for q in a) for a in p.values()]
  samples=sorted(sum(rnd.choices(data,k=len(data)))/len(data) for i in range(5000))
  vals.extend([st.mean(data),samples[125],samples[-126]])
 print(name,sum(map(len,p.values())),*[round(x,4) for x in vals])
