from pathlib import Path
import collections as co,csv,statistics as stat,math,random
from decimal import Decimal as D
r=co.defaultdict(dict)
for x in csv.DictReader(open('margin.csv')):
 assert x['valid']=='1'
 r[x['file']][x['arm']]=x
assert len(r)==25
scores=lambda a:sum(D(q[a]['points'])for q in r.values())
d=[float(q['v35b']['points'])-float(q['v27b']['points'])for q in r.values()]
rand=random.Random(131)
v=sorted(sum(rand.choices(d,k=len(d))) for _ in range(10000))
wlt=' / '.join(str(sum((x>0)-(x<0)==i for x in d))for i in [1,-1,0])
w=sorted((float(q['v35b']['time']),k)for k,q in r.items())
peak=max(float(q['v35b']['rss'])for q in r.values())
h=Path('report.md.in').read_text()
row=f"| v35b, standard at default time | 25 | {scores('v35b'):.4f} | {scores('v27b'):.4f} | {sum(d):+.4f} | {v[249]:+.3f} to {v[9749]:+.3f} | {wlt} |"
timing=f'''The initial v35b timing run at 4.75 seconds with eight workers had two wall-time failures. v35b took 5.012 seconds on one case and v27b took 5.039 on another. Both returned legal orders. Both timeouts were charged zero in standard_b.csv, producing 865.9250 and 875.5960. The v35b time utility check on a 497-agent instance measured 4.75 seconds and 27.17 MiB.

**Final timing.** I reduced the default search budget to 4.60 seconds, which also lowers the inherited wall guard to about 4.765 seconds. In the four-worker rerun all 75 outputs passed. The slowest v35b run took {w[-1][0]:.3f} seconds. Its highest measured RSS was {peak:.2f} MiB. The v20 control scored {scores('v20'):.4f}. The old and new timing results are separate because both the time budget and the load changed. The 2-second panels used an explicit override. Normalized assembly was checked for the default string change. No run on the official machines was available.'''
lines=Path('witness.log').read_text().splitlines()
witness='## A measured effect inside the search\n\n'
for line in lines:
 if line.startswith('obs '):
  n=line.split()[1];a,b,c,e=line.split()[-4:]
  witness+=f'On {n} instrumented development cases, {c} projection attempts produced {e} new feasible records. These are intermediate records and can later be overtaken. '
if any(t.startswith('prior ')for t in lines):
 name=next(t.split()[0]for t in lines if t.startswith('dev0_'))
 prior=next(t.split()[-1]for t in lines if t.startswith('prior '))
 repaired=next(t.split()[-1]for t in lines if t.startswith('repaired '))
 witness+=f'On {name} the previous feasible record was {prior}. The supplied scorer rejected the relaxed order and gave {repaired} to its repair. The three orders are saved alongside witness.log.'
h=h.replace('@row',row).replace('@margin',timing).replace('@witness',witness)
Path('../../results/analyses/v35_analysis.md').write_text(h)
