import csv,re,sys,statistics as st
from collections import defaultdict
from pathlib import Path
root=Path('bin/altitude')/sys.argv[1]
res=defaultdict(dict)
for r in csv.DictReader((root/'scores.csv').open()):res[r['file']][r['arm']]=float(r['points'])
def edge(k,f):
 a=(root/(k+'_'+f+'.out')).read_text().split()
 return set(zip(a,a[1:]))
for k in sorted(next(iter(res.values()))):
 delta=[];ov=[];loops=[]
 for f,r in res.items():
  if all(key in r for key in ('v38','repeat',k)):
   delta.append(r[k]-.5*(r['v38']+r['repeat']))
   ov.append(len(edge(k,f)&edge('v38',f))/max(1,len(edge(k,f))))
   log=(root/(k+'_'+f+'.log')).read_text()
   loops.extend(int(x) for x in re.findall('passes (\\d+)',log))
 if len(delta)>1:print('%-10s n %d avg %+.5f SE %.5f wins %d overlap %.3f avg passes %.1f'%(k,len(delta),st.mean(delta),st.stdev(delta)/len(delta)**.5,sum(x>0 for x in delta),st.mean(ov),st.mean(loops or [0])))
