import csv,statistics as st,json
from collections import defaultdict
d=defaultdict(list);t=defaultdict(list)
start=False
for r in csv.DictReader(open('research/results/official_results.csv')):
 if r['version']=='dunlin_g23': start=True
 if start:
  d[int(r['test'])].append(float(r['points']))
for g in ['full1','full2']:
 for r in csv.DictReader(open('research/experiments/oriel915/'+g+'.csv')):
  if r['case'].startswith('mix'):t[int(r['case'].split('/p')[1][:2])].append(float(r['score']))
for i,p in enumerate(json.load(open('research/tools/cfbench/profiles.json'))['profiles'],1):
 print('%2d %3d %10s %.3f (%.3f) %.2f (%.2f)'%(i,p['n'],p['family'],st.mean(d[i]),st.stdev(d[i]),st.mean(t[i]),st.stdev(t[i])),*[p.get('params',{}).get(j)for j in ('win','edges','plant','chain','rcorr','gexp')])
