from pathlib import Path
import csv,collections,statistics as st,math
s=collections.defaultdict(dict)
for x in csv.DictReader(open('../../results/official_results.csv')):
 s[x['version']][int(x['test'])]=float(x['points'])
m=collections.defaultdict(dict)
for x in csv.DictReader(open('../v27/fast.csv')):
 if x['family'].startswith('proxy'):
  m[x['file']][x['arm']]=float(x['points'])
by=collections.defaultdict(list)
for f,v in m.items():by[int(f.split('_')[1])].append(v['v27b']-v['v26b'])
for v in ['v26b']:
 x=[st.mean(by[i])for i in range(1,26)]
 y=[s['v27b'][i]-s[v][i]for i in range(1,26)]
 print(v,*[round(z,5) for z in (sum(x),sum(y),st.mean(abs(a-b)for a,b in zip(x,y)),st.mean(map(abs,y)),st.correlation(x,y))])
