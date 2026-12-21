"""Descriptive comparison. Give each input equal weight despite different repeat counts."""
from collections import defaultdict
import csv,math,statistics as st,random
def delta(rows,fixed):
 m=defaultdict(dict)
 for r in rows:
  if r['arm'] not in (fixed,'v27b'):continue
  i=int(r['file'].split('_')[1])
  m[i][r.get('seed',0),r['arm']]=float(r['points'])
 assert len(m)==25
 return [st.mean(v-d[k,'v27b'] for (k,a),v in d.items()if a==fixed) for i,d in sorted(m.items())]
def load(f):
 return list(csv.DictReader(open(f+'.csv')))
for a,base in [('v28','standard'),('v28b','standard_b'),('v28c','standard_c')]:
 first=delta(load(base),a);fresh=delta(load('holdout'),a)
 if a!='v28c':
  repeat=delta(load('repeat'),a)
  regular=[(x+3*y)/4 for x,y in zip(first,repeat)]
 else:regular=first
 d=[(x+y)/2 for x,y in zip(regular,fresh)]
 u=random.Random(428125)
 bs=sorted(sum(u.choices(d,k=25)) for _ in range(10000))
 print(a,'original avg %.6f fresh %.6f both %.6f 95%% interval %.5f %.5f'%(sum(regular),sum(fresh),sum(d),bs[249],bs[9749]))
