from pathlib import Path
from collections import defaultdict
import csv,statistics as st,math,sys
root=Path("bin/quarry")/sys.argv[1]
data=defaultdict(dict)
for row in csv.DictReader((root/'scores.csv').open()):
 data[row['file']][row['arm']]=list(map(float,[row['points'],row['cost'],row['risk']]))
keys=set.union(*(set(v) for v in data.values()));data={k:r for k,r in data.items() if len(r)==len(keys)}
if len(data)<2:quit()
z=1 if sys.argv[2:3]==['wide'] else 25
print(len(data),'cases, scale',z)
print('arm            pts       d38     SE    d36c    SE   quality   token   risk   dp    band   legal  count  iterM')
for key in sorted(keys):
 rows=[];diag=[]
 for f,arms in data.items():
  a,c,r=arms[key]
  d=C=R=0
  for control in ('v38','repeat'):
   b,x,y=arms[control];rate=(a-b)/math.log(a/b) if a!=b else a
   d+=(a-b)*.5;C+=rate*(x-c)*.5;R+=rate*(y-r)*.001
  rows.append([a,d,a-arms['v36c'][0],d-C-R,C,R])
  for s in (root/(key+'_'+f+'.log')).read_text().splitlines():
   if s.startswith("trace "):diag.append(list(map(float,s.split()[1:])))
 def mean(i):return st.mean(t[i] for t in rows)*z
 def se(i):return st.stdev(t[i] for t in rows)*z/len(rows)**.5
 def met(i):return st.mean(t[i] for t in diag) if diag else 0.
 print('%-12s %8.4f %+7.4f %.4f %+7.4f %.4f %+6.3f %+6.3f %+6.3f %6.3f %6.3f %5.1f %4.0f %6.2f'%(key,mean(0),mean(1),se(1),mean(2),se(2),mean(3),mean(4),mean(5),z*met(0),z*met(1),met(2),met(3),met(4)))
