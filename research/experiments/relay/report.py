import csv,statistics as st,collections,math,re,sys
from pathlib import Path
D=Path('bin/relay')/sys.argv[1]; arms=collections.defaultdict(list);data=collections.defaultdict(dict)
for a in csv.DictReader((D/'scores.csv').open()):data[a['file']][a['arm']]=list(map(float,[a['points'],a['cost'],a['risk']]))
keys=set.union(*(set(r) for r in data.values()))
for f,d in sorted(data.items()):
 if len(d)!=len(keys):continue
 for key,(s,c,r) in d.items():
  t=a=b=0
  for u in ('base','repeat'):
   p,x,y=d[u];l=(p-s)/math.log(p/s) if p!=s else p;t+=.5*(s-p);a+=.5*(x-c)*l;b+=.001*(y-r)*l
  l=(D/(key+'_'+f+'.log')).read_text()
  def find(s,default=0):
   m=re.findall(s+r' ([-.0-9]+)',l);return float(m[-1]) if m else default
  arms[key].append([f[:3],s,t,t-a-b,a,b,find('improvement'),find('iters')/1e6,find('temp'),find('dp'),find('pairs')])
def table(key,v):
 z=1 if 'wide' in sys.argv else 25;m=lambda i:st.mean(x[i] for x in v)
 print('%-9s %3d %8.4f %+7.4f (%6.4f) %+.3f %+.3f %+.3f DP %+.4f it %.2f T %.3f t %.3f pairs %.0f'%(key,len(v),z*m(1),z*m(2),z*st.stdev(x[2] for x in v)/len(v)**.5,z*m(3),z*m(4),z*m(5),z*m(6),m(7),m(8),m(9),m(10)))
for k,v in sorted(arms.items()):
 if k in sys.argv[2:]:
  for p in sorted(set(x[0] for x in v)):
   print(p,*['%+.3f'%st.mean(x[j] for x in v if x[0]==p) for j in range(2,10)])
 if len(v)>1:table(k,v)
