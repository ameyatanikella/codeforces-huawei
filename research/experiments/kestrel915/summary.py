"""Pool matched comparisons across held-out families by solver ID."""
import csv,sys,random,math,statistics as st,collections
from pathlib import Path
root=Path(__file__).parent
alias={'slim_select_recover':'k915s','recover':'k915r','pair':'k915a'}
x=collections.defaultdict(dict)
for k in sys.argv[1:]:
 for r in csv.DictReader((root/(k+'.csv')).open()):
  assert float(r['points'])>0
  x[r['case']][alias.get(r['solver'],r['solver'])]=float(r['points'])
print('solver n gain/25 se 95% bootstrap win loss mean-vs-Dunlin n')
rng=random.Random(9134781)
for name in sorted(set().union(*(r.keys()for r in x.values()))):
 if name.startswith('kagu_min') or name.endswith(':r'):continue
 cases=[r for r in x.values() if {'kagu_min','kagu_min:r',name}<=r.keys()]
 if len(cases)<5:continue
 v=[25*(r[name]-(r['kagu_min']+r['kagu_min:r'])/2)for r in cases]
 w=[25*(r[name]-r['dunlin_min'])for r in cases if 'dunlin_min' in r]
 boots=sorted(sum(rng.choices(v,k=len(v)))/len(v)for _ in range(5000))
 print(f'{name:22} {len(v):3} {st.mean(v):+.3f} {st.stdev(v)/math.sqrt(len(v)):.3f} [{boots[125]:+.3f}, {boots[-126]:+.3f}] {sum(x>1e-6 for x in v):3} {sum(x< -1e-6 for x in v):3}',f'{st.mean(w):+.3f} {len(w):3}' if w else '-')
