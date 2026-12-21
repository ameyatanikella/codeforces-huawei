import os,sys,statistics as st,collections as co
from pathlib import Path
r=Path(os.environ['D']);m=co.defaultdict(list)
for p in sorted((r/'history').glob('*_visits.err')):
 n=int(p.name.split('_N')[1].split('_')[0])
 if n<200:continue
 for l in p.read_text().splitlines():
  if l.startswith('VISIT '):
   j,v,a,b,*q=map(int,l.split()[1:])
   if not v or not a:continue
   m[j].append([v,a,b,b/a,*[x/v for x in q[:-1]],q[-1]/a])
print('phase accepted arcs unique fraction, fraction of states repeated within 2,4,8,16,...512 acceptances, fraction arcs readded within 16')
for k,a in m.items():
 u=[st.mean(b)for b in zip(*a)]
 print(k,len(a),*map(round,u[:3]),*[round(x,3) for x in u[3:]])
