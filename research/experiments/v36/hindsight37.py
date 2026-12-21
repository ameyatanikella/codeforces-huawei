"""Exact per-case arithmetic for the best reported scores. No instance identities enter a solver."""
from collections import defaultdict
from decimal import Decimal as D
from pathlib import Path
import csv, itertools
P=Path('../../results')
def compare():
 table=defaultdict(dict)
 times=defaultdict(dict)
 for r in csv.DictReader((P/'official_results.csv').open()):
  i=int(r['test']);k=r['version']
  assert i not in table[k]
  table[k][i]=D(r['points'])
  times[k][i]=int(r['time_ms'] or 0)
 cols=list(range(1,26))
 whole=[k for k,d in table.items()if sorted(d)==cols]
 assert set(table)-set(whole)=={'v3.1_g23'}
 def score(pool):return sum(max(table[t][i]for t in pool)for i in cols)
 def arg(pool):return max(pool,key=lambda e:(score(e),e))
 alltags=tuple(table.keys())
 base='v36d_g20'
 runs=len(alltags)
 peak={i:max(table[t][i]for t in alltags if i in table[t])for i in cols}
 achievers={i:{t for t in alltags if table[t].get(i)==peak[i]} for i in cols}
 must={next(iter(z))for z in achievers.values()if len(z)==1}
 def complete(picked):
  free=[z for z in achievers.values()if not picked&z]
  if not free:return tuple(sorted(picked))
  return min((complete(picked|{t})for t in min(free,key=len)),key=lambda arr:(len(arr),arr))
 wins=complete(must)
 assert score(wins)==sum(peak.values())
 t=[sum(times[k][j]for k in wins)/1000 for j in cols]
 obs=[arg(itertools.combinations(whole,n))for n in (1,2)]
 labels=['Best run','Best pair chosen in hindsight','Both v36d runs','Both v37c runs','All reported runs']
 pools=obs+[('v36d_g20','v36d_g23'),('v37c_g20','v37c_g23'),wins]
 out=['# How much can picking winners recover?','',
  f'The [official log](../official_results.csv) contains {runs} reports, {len(whole)} complete. The v3.1 G++23 report lacks case 25 and supplies no per-case record. Take the largest observed score for each case, allowing all reported versions and compilers. Their sum is {score(wins):.10f}. The highest single total is {score(obs[0]):.10f}. The difference is {score(wins)-score(obs[0]):.10f}. To reach 915, a new approach must gain at least {915-score(wins):.10f} beyond this hindsight choice.','',
  '| Available results | Score | Gain over v36d G++20 | Short of 915 |','|---|---:|---:|---:|']
 for desc,items in zip(labels,pools):
  q=score(items);out+=[f'| {desc} | {q:.10f} | {q-score([base]):+.5f} | {915-q:.5f} |']
 out+=['',f'The best pair consists of {" and ".join(obs[1])}. For each case it gets the higher of the two observed scores. Taking the best of all {runs} requires at least {len(wins)} runs. The unique winners alone require {len(must)}. The calculation handles exact ties by searching for the smallest set of additional runs that covers all remaining cases.','',
  f'Adding the measured times for the {len(wins)} selected reports gives an average of {sum(t)/25:.3f} seconds per case, ranging from {min(t):.3f} to {max(t):.3f}. These are separate launches. They include repeated setup and illustrate what separate launches cost under the five-second limit. A reported score does not supply its winning order. The judge also runs new inputs in the final phase. The historical choices are never used in the solver.','',
  '| Case | Best score | Difference from v36d G++20 | One run achieving it | Tied runs |','|---:|---:|---:|---|---:|']
 for i in cols:
  s=sorted(set(wins)&achievers[i])[0]
  out.append(f'| {i} | {peak[i]:.10f} | {peak[i]-table[base][i]:+.5f} | {s} | {len(achievers[i])} |')
 (P/'v37/hindsight.md').write_text('\n'.join(out)+'\n')
 print('\n'.join(out[4:15]))
if __name__=='__main__':compare()
