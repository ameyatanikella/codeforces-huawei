from pathlib import Path
import csv,statistics as st
from collections import defaultdict
d=Path(__file__).parent
def rows(n):
 return list(csv.DictReader((d/(n+'.csv')).open()))
def write(tag,head,items):
 with (d/(tag+'.csv')).open('w',newline='')as f:
  w=csv.writer(f);w.writerow(head.split());w.writerows(items)
groups=defaultdict(list)
for q in rows('pace'):groups[q['method']].append([float(q[v])for v in ['trials','accepts','samples','duration','total']])
times=[]
for k,z in groups.items():
 n,y,c,t,dt=map(sum,zip(*z))
 if n and c:times.append([k,int(n),int(y),int(c),round(y/n,6),round(1e9*t/c,1),round(n*t/c/dt,4)])
write('time_samples','move attempts accepted measurements accepted_fraction mean_ns estimated_walk_fraction',times)
print('sampled chain share (inclusive)',round(sum(q[-1]for q in times if q[0].startswith('c')),3))
a=rows('assignments')
base={(q['case'],q['seed']):float(q['points'])for q in rows('distinct')if q['arm']=='eddy'}
stats=[]
for arm in ['single','blocks']:
 z={(q['case'],q['seed']):q for q in a if q['kernel']==arm}
 assert len(base)==len(z)==200
 assert all(base[k]==float(q['before'])<=float(q['after'])for k,q in z.items())
 gain=lambda k:float(z[k]['after'])-base[k]
 changes=[sum(int(q[k])for q in z.values())for k in ['trials','changes','accepted']]
 delta=[25*st.mean(gain(k)for k in base if k[1]==s)for s in sorted(set(q[1]for q in base),key=int)]
 minima=25*st.mean(min(float(q['after'])for q in z.values()if q['case']==p)-min(v for (e,_),v in base.items()if e==p)for p in set(k[0]for k in base))
 stats.append([arm,len(z),*changes,st.mean(delta),minima,*delta])
 print(arm,len(z),*changes,st.mean(delta),minima)
write('match_summary','method runs attempts changes improvements delta25 min_delta25 45871 227791 376351 693413',stats)
