"""Summary of later calls, all counted after current eligibility checks."""
from pathlib import Path
from collections import defaultdict
import statistics as st,sys,csv
d=Path(__file__).parent;b=Path('bin/sparrow')
groups=defaultdict(list)
for k in sys.argv[1:]:
 for r in csv.DictReader((d/(k+'.csv')).open()):
  a,c=r['name'],r['case']
  if not a.startswith('crescent:'):continue
  f=(b/k/(c+'_'+a+'.log')).read_text()
  v=next((l.split()[1:]for l in f.splitlines()if l.startswith('crescent ')),None)
  if not v:continue
  assert float(r['points'])>0
  it,ac,p,l,o,h,q,t,c,g=map(float,v)
  if int(a.split(':')[1])&16777216:assert c==l
  groups[a].append(list(map(float,v)))
print('arm inputs stepsM keptK liveK later% gainPerLive triesK won% checked')
for a,v in sorted(groups.items(),key=lambda q:int(q[0].split(':')[1])):
 it,ac,p,l,o,h,q,t,c,g=map(sum,zip(*v))
 n=len(v)
 print('%-19s %3d %6.2f %6.1f %6.1f %6.2f %7.5f %6.1f %6.2f %d'%(a,n,it/n/1e6,ac/n/1e3,l/n/1e3,h*100/max(1,l),g/max(1,l),q/n/1e3,t*100/max(1,q),c))
