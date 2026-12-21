import csv
from pathlib import Path
from collections import defaultdict
import statistics as st
d=Path(__file__).parent
for t in sorted(d.glob('*.csv')):
 if not t.open().readline().startswith('case,seed,arm,time,points,cost,budget'):continue
 rr=list(csv.DictReader(t.open()));build=defaultdict(dict)
 for r in rr:
  assert float(r['points'])>0 and 0<=int(r['cost'])<=int(r['budget'])
  build[r['arm']][r['case'],r['seed']]=float(r['points'])
 if 'spinnaker'not in build or 'tempo'not in build:continue
 common=set.intersection(*[set(z)for z in build.values()])
 print(t.stem,len(common),*[k+' %+.3f'%(25*st.mean(z[x]-build['eddy'][x]for x in common))for k,z in build.items() if k!='eddy'])
