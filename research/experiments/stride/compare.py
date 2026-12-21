import sys,math,statistics as st,csv
from bench import read
from collections import defaultdict
from pathlib import Path
def combine(tags):
 delta=defaultdict(list)
 for tag in tags:
  a=read(tag)
  for k,x in a.items():
   for f,p in x.items():
    if f in a['v39b'] and f in a['repeat']:
     delta[k].append((tag,f,p-(a['v39b'][f]+a['repeat'][f])/2))
 for k,x in delta.items():
  if k in ['v39b','repeat','v38','v36d']:continue
  vals=[v for *_,v in x]
  d=defaultdict(list)
  for tag,f,v in x:d[f[:3]].append(v)
  print('%-12s %3d %+.4f ±%.4f  W/T/L %d/%d/%d  (min %.3f, max %.3f)'%(k,len(x),25*st.mean(vals),25*st.stdev(vals)/len(vals)**.5,sum(v>1e-7 for v in vals),sum(abs(v)<=1e-7 for v in vals),sum(v< -1e-7 for v in vals),min(vals),max(vals)))
if __name__=='__main__':combine(sys.argv[1:])
