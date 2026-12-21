"""Divide paired gains by independent groups and observable input characteristics."""
import csv,collections,statistics as st,sys,math
from bench import B,D,suite
d=collections.defaultdict(dict)
data={}
for tag in sys.argv[1].split(','):
 for r in csv.DictReader((D/(tag+'.csv')).open()):
  c=r['case']
  d[r['arm']][c]=float(r['score'])
  if 'cost' in r and r['arm']=='kagu':
   data[c]=[float(r['cost'])/float(r['budget']),float(r['gain'])/int(c.split('_N')[-1]),float(r['risk'])/int(c.split('_N')[-1])]
base=sys.argv[2].split(',')
def scores(k):return st.mean(d[a][k]for a in base)
def collect(a,method,qs):
 vals=[]
 for k in qs:
  try:t=(d[a][k]-scores(k))*25
  except KeyError:continue
  vals.append(t)
 if len(vals)>2:print(f'{a[:22]:22s} {method:18s} {len(vals):4} {st.mean(vals):+.3f} ± {st.stdev(vals)/math.sqrt(len(vals)):.3f} {sum(x>1e-7 for x in vals)}/{sum(x<-1e-7 for x in vals)}')
for a in sys.argv[3:]:
 for kind in ['tight budget','loose','moderate','any']:
  qq=[k for k,(q,g,h) in data.items() if kind=='any' or ('tight budget' if q>.97 else 'loose' if q<.7 else 'moderate')==kind]
  collect(a,kind,qq)
