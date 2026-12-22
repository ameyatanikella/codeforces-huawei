"""Paired comparisons with siblings grouped by generator profile."""
from pathlib import Path
import csv,statistics as st,sys,math
from collections import defaultdict
d=Path(__file__).parent
rows=defaultdict(dict)
for name in sys.argv[1:]:
 for r in csv.DictReader(open(d/(name+'.csv'))):
  rows[name,r['case']][r['arm']]=[float(r[x]) for x in ['points','iters','accepted','tide']]
for arm in sorted(set().union(*[set(r) for r in rows.values()])-{'memo','repeat'}):
 groups=defaultdict(list)
 rates=[];win=tie=0
 for (panel,case),r in rows.items():
  if arm not in r:continue
  base=[(a+b)/2 for a,b in zip(r['memo'],r['repeat'])]
  diff=r[arm][0]-base[0];groups[case[:3]].append(diff)
  win+=diff>1e-8;tie+=abs(diff)<1e-8
  if base[1]>0 and base[2]>0:rates.append([x/b for x,b in zip(r[arm][1:],base[1:])])
 a=list(map(st.mean,groups.values()))
 if len(a)<2:continue
 print(arm,sum(map(len,groups.values())),win,tie,*(round(q,4) for q in [25*st.mean(a),25*st.stdev(a)/math.sqrt(len(a)),*map(st.median,zip(*rates))]))
