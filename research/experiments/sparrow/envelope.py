"""Descriptive upper envelope of recorded outcomes over the same 25 cases.
No input or case identity is exposed to any solver. This says nothing
about the best possible value of the routing problem itself."""
from reported import *
import csv,sys
from pathlib import Path
from collections import defaultdict
d=Path(__file__).parent
def measured():
 v=defaultdict(dict)
 for row in csv.DictReader((d.parent.parent/'results'/'official_results.csv').open()):
  k=row['version'];j=int(row['test'])
  assert j not in v[k]or v[k][j]==D(row['points'])
  v[k][j]=D(row['points'])
 return {k:tuple(r[i+1]for i in range(25))for k,r in v.items()if len(r)==25 and set(r)==set(range(1,26))}
def display(t):
 try:return str(tally(t))
 except ValueError:return str(sum(v.quantize(D('.001'),rounding=ROUND_HALF_UP)for v in t))+'*'
def analyze():
 obs=measured();k=[r.split()[1]+'_g23'for r in (d/'runs.tsv').read_text().splitlines()]
 assert all(a in obs for a in k)
 prior={a:v for a,v in obs.items()if a not in k}
 def maxof(v):return tuple(map(max,zip(*v)))
 old=maxof(prior.values());last=old
 print('Archived complete',len(obs),'G++23 series',len(k),'previous and other',len(prior))
 print('through               overall   group   gain raw improved cases')
 for i in sorted(set([q for q in [0,22,36,51,63,66,69,72,75,78,81,84,87,90,93,96,99]if q<len(k)]+[len(k)])):
  top=maxof([old]+[obs[x] for x in k[:i]])
  group=display(maxof([obs[x]for x in k[:i]]))if i else '-'
  print('%3d %-16s%9s%9s %+.5f %3d'%(i,k[i-1]if i else'prior',display(top),group,sum(top)-sum(last),sum(a>b for a,b in zip(top,last))))
  last=top
 print('Greedy selection of additional complete programs by raw marginal gain')
 chosen=[];a=[D(0)]*25
 for i in range(10):
  b=max(obs,key=lambda j:sum(map(max,a,obs[j])))
  h=maxof([a,obs[b]])
  if sum(h)==sum(a):break
  print(i+1,b,display(h),'%+.5f'%(sum(h)-sum(a)),sum(x>y for x,y in zip(h,a)))
  chosen.append(b);a=list(h)
 final=last
 print('Beyond best entry +%.5f. Remaining %.5f to 915 before rounding.'%(sum(final)-max(map(sum,obs.values())),D(915)-sum(final)))
if __name__=='__main__':analyze()
