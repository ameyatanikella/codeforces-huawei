"""Independent panel. Report all solvers, including absolute minima,
family totals by generator variant and paired order statistics."""
from collections import defaultdict
from pathlib import Path
from four import seeds
import csv,json,statistics as st
d=Path(__file__).parent
meta=json.loads((d/'tidalset.json').read_text())['cases']
def collect():
 a=defaultdict(dict)
 for r in csv.DictReader((d/'tidal.csv').open()):
  assert 0<=int(r['cost'])<=int(r['budget'])
  k=r['case'],int(r['seed'])
  assert k not in a[r['arm']]
  a[r['arm']][k]=float(r['points'])
 assert len(a)==5 and all(len(t)==200 for t in a.values())
 fields=['arm','subset','cases','mean25','worst25','lowest_seed_total','case_min','diff_gem','min_case_diff_gem','max_case_diff_gem','wins','losses',*seeds]
 with (d/'matched_scores.csv').open('w',newline='')as f:
  w=csv.writer(f);w.writerow(fields)
  for subset in ['all','original','shifted']:
   cases=[e['id']for e in meta if subset=='all'or subset==['original','shifted'][e['sibling']]]
   for k in ['gem','tip','compass','reef','cove']:
    v=[[a[k][c,s]for s in seeds]for c in cases]
    delta=[st.mean(row)-st.mean(a['gem'][c,s]for s in seeds)for c,row in zip(cases,v)]
    total=[25*st.mean(x)for x in zip(*v)]
    data=[st.mean(total),25*st.mean(map(min,v)),min(total),min(map(min,v)),25*st.mean(delta),min(delta),max(delta),sum(t>1e-8 for t in delta),sum(t< -1e-8 for t in delta),*total]
    out=[k,subset,len(v),*[round(q,6)for q in data]]
    w.writerow(out)
    if subset=='all':print(*out)
if __name__=='__main__':collect()
