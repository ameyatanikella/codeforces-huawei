from pathlib import Path
import csv,collections,statistics as st,math
s=collections.defaultdict(dict)
for x in csv.DictReader(open('../../results/official_results.csv')):
 s[x['version']][int(x['test'])]=float(x['points'])
m=collections.defaultdict(dict)
for x in csv.DictReader(open('../v26/comparison.csv')):
 if x['family'].startswith('proxy'):
  m[x['file']][x['arm']]=float(x['points'])
by=collections.defaultdict(list)
for f,v in m.items():by[int(f.split('_')[1])].append(v['noRepair']-v['v25'])
for v in ['v25_g20','v25_g23']:
 x=[st.mean(by[i])for i in range(1,26)]
 y=[s['v26b'][i]-s[v][i]for i in range(1,26)]
 print(v,*[round(z,5) for z in (sum(x),sum(y),st.mean(abs(a-b)for a,b in zip(x,y)),st.mean(map(abs,y)),st.correlation(x,y))])
