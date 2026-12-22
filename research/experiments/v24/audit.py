import csv,math,statistics as st
from collections import defaultdict
from decimal import Decimal as D
from pathlib import Path
p=Path('../../results/official_results.csv')
r=list(csv.DictReader(open(p)))
x=list(csv.DictReader(open('v23_judge.csv')))
assert len(x)==25 and list(range(1,26))==[int(t['test'])for t in x]
if not any(t['version']=='v23' for t in r):
 assert p.read_bytes().endswith(b'\n')
 with p.open('a',newline='')as f:
  csv.DictWriter(f,list(r[0]),lineterminator='\n').writerows(x)
 r=list(csv.DictReader(open(p)))
assert [t for t in r if t['version']=='v23']==x
a=defaultdict(dict);scores=defaultdict(lambda:defaultdict(list))
for row in r:a[row['version']][int(row['test'])]=D(row['points'])
for row in csv.DictReader(open('../v23/confirm.csv')):
 if row['family'].startswith('proxy'):scores[row['arm']][int(row['file'].split('_')[1])].append(float(row['points']))
I=range(1,26)
z=a['v23'];print('total gap mean_ms peak_ms peak_mb',sum(z.values()),914-sum(z.values()),st.mean(int(t['time_ms']) for t in x),max(int(t['time_ms']) for t in x),max(int(t['mem_mb'])for t in x))
print('oracle',sum(max(t[i]for t in a.values()if i in t)for i in I))
for v in ('v20','v22'):
 d=[float(z[i]-a[v][i]) for i in I];q=[st.mean(scores['v23'][i])-st.mean(scores[v][i])for i in I]
 print(v,sum(z.values())-sum(a[v].values()),[sum(t>0 for t in d),sum(t<0 for t in d)],'raw corr mae flat',*[round(s,4)for s in (sum(q),st.correlation(q,d),st.mean(abs(j-k)for j,k in zip(d,q)),st.mean(map(abs,d)))])
 print('loss win',sorted((round(t,4),i)for i,t in zip(I,d))[:4],sorted((round(t,4),i)for i,t in zip(I,d))[-4:])
with open('../../results/scorecards/v23_official.csv','w')as f:
 w=csv.writer(f); w.writerow(['test','ms','MiB','v20','v22','v23','vs_v20','vs_v22','model_vs_v20','error','best_recorded'])
 for i,t in zip(I,x):
  d=st.mean(scores['v23'][i])-st.mean(scores['v20'][i])
  w.writerow([i,t['time_ms'],t['mem_mb'],a['v20'][i],a['v22'][i],z[i],z[i]-a['v20'][i],z[i]-a['v22'][i],d,d-float(z[i]-a['v20'][i]),max(v[i] for v in a.values()if i in v)])
