"""Point contributions on paired inputs versus the original Dunlin control."""
from release_pairs import load,compare_pair
import statistics as st
def contributions(tags,names,totals):
 rows=load(tags);out=[]
 for k in names:
  a=k+'_min'
  pairs=[compare_pair(s[a],s['dunlin_min'])for s in rows.values()if a in s and 'dunlin_min'in s]
  if len(pairs)!=len(rows):continue
  net=[p[0]for p in pairs]
  err=st.stdev(net)/len(net)**.5
  local,bill,risk,quality=map(st.mean,zip(*pairs))
  out.append(dict(name=k,local=local,se=err,bill=bill,risk=risk,quality=quality,
            judge=totals[k]-totals['dunlin'],count=len(net)))
 return sorted(out,key=lambda v:-v['bill'])
