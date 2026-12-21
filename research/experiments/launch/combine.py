from pathlib import Path
from collections import defaultdict
import statistics as st,csv,sys
data=defaultdict(dict)
profiles=defaultdict(set)
for t in sys.argv[1:]:
 r=list(csv.DictReader((Path('bin/cf_local/runs')/t/'scores.csv').open()))
 assert len(r)>=400 and all(x['status']=='OK'for x in r)
 keys=set(x['input_sha']for x in r)
 assert len(keys)==100 and keys.isdisjoint(data.keys())
 for x in r:
  data[x['input_sha']][x['arm']]=float(x['points'])
  profiles[x['profile']].add(x['input_sha'])
print('inputs',len(data),'profiles',len(profiles))
for name in sorted(set.intersection(*(set(x)for x in data.values()))):
 def diff(x):
  return x[name]-.5*(x['v38_original']+x['repeat38'])
 d=[diff(x)for x in data.values()]
 p=[st.mean(diff(data[k])for k in keys)for keys in profiles.values()]
 print(name,'%.5f   delta %+.5f   SE %.5f   grouped SE %.5f'%(25*st.mean(x[name]for x in data.values()),25*st.mean(d),25*st.stdev(d)/len(d)**.5,5*st.stdev(p)),sum(x>1e-9 for x in d),sum(x< -1e-9 for x in d),sum(abs(x)<=1e-9 for x in d))
