# The 25 generator profiles have fixed weight. Keep all random seeds for
# one matched input in the same row. Center uncertainty within each panel
# and family, without pooling together machines or phases.
import csv,random,statistics as st,math
from pathlib import Path
from collections import defaultdict
rows=defaultdict(dict)
for batch in ['ascent100','aloft100','glide100']:
 for r in csv.DictReader(open('bin/cf_local/runs/'+batch+'/scores.csv')):
  assert r['status']=='OK'
  rows[batch,r['file']][r['arm']]=float(r['points'])
assert len(rows)==300
for strategy in ['altitude','updraft','glide']:
 for ref in ['v38mean','v39b']:
  a=defaultdict(list)
  for (batch,f),scores in rows.items():
   if strategy in scores:
    v=scores[strategy]-(.5*(scores['v38_original']+scores['repeat38'])if ref=='v38mean' else scores[ref])
    a[batch,f[:3]].append(v)
  assert all(len(x)==4 for x in a.values())
  n=len(a)//25; total=sum(st.mean(x)for x in a.values())/n
  se=math.sqrt(sum(st.variance(x)/4 for x in a.values()))/n
  print(strategy,ref,n*100,'point estimate %.4f within-stratum SE %.4f approximate 95%% interval [%.4f, %.4f]'%(total,se,total-1.96*se,total+1.96*se))
