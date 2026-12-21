from pathlib import Path
import sys,csv
from collections import defaultdict
import statistics as st
def review(name):
 a=defaultdict(dict)
 for x in csv.DictReader(open('bin/cf_local/runs/'+name+'/scores.csv')):
  f=x['file']
  a[f][x['arm']]=(float(x['points']),float(x['cpu']),float(x['G']),float(x['E']),float(x['cost'])/float(x['B']))
 print(name,'all rows retained. Time groups use the two original controls')
 for k in ['altitude','updraft','sundial','v39b','v36d']:
  groups=defaultdict(list)
  for f,l in a.items():
   if any(z not in l for z in (k,'v38_original','repeat38')):continue
   q=.5*(l['v38_original'][1]+l['repeat38'][1])
   x=l[k][0]-.5*(l['v38_original'][0]+l['repeat38'][0])
   groups['short' if q<1.5 else 'longer'].append(x)
   groups['wide' if f[:3] in ('p03','p10','p23')else 'other'].append(x)
  for label,v in sorted(groups.items()):
   if len(v)>1:print('%12s %7s %d mean %+.5f SE %.5f'%(k,label,len(v),st.mean(v),st.stdev(v)/len(v)**.5))
for f in sys.argv[1:]:review(f)
