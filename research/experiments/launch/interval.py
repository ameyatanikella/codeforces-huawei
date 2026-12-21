from pathlib import Path
import csv,sys,statistics as st,math,random
from collections import defaultdict
d=Path('bin/cf_local/runs')
pool=defaultdict(dict)
for tag in ('hullstart100','hullhold100'):
 for row in csv.DictReader((d/tag/'scores.csv').open()):
  pool[(row['input_sha'],row['profile'])][row['arm']]=row
rng=random.Random(2291)
for key in ('sundial','meridian'):
 z=[];profiles=defaultdict(list);wins=0;excess=[]
 for (f,p),r in pool.items():
  def value(arm):return float(r[arm]['points'])
  t=value(key)-.5*(value('v38_original')+value('repeat38'))
  profiles[p].append(t);z.append(t);wins+=t>1.e-9;excess.append(value(key)-max(value('v38_original'),value('repeat38')))
 print(key,'mean, median, beats both, loses to both, vs best v38',*[round(q,5)for q in [25*st.mean(z),25*st.median(z),sum(x>1.e-9 for x in excess),sum(float(r[key]['points'])<min(float(r[k]['points'])for k in ['v38_original','repeat38'])-1.e-9 for r in pool.values()),25*st.mean(excess)]])
 print('profile sums',*(k+'%+.4f'%st.mean(v) for k,v in sorted(profiles.items(),key=lambda x:int(x[0]))))
 lo,hi=st.mean(z)-1.972*st.stdev(z)/len(z)**.5,st.mean(z)+1.972*st.stdev(z)/len(z)**.5
 print('paired 95% interval, per 25',round(25*lo,4),round(25*hi,4))
