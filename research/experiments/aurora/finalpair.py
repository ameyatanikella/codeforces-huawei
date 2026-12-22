"""Compare the same control search under measured CPU time on four
different suites. The solver's default Windows watchdog is inactive."""
import csv,statistics as st
from pathlib import Path
from compare_seeds import rows,seeds
from paired_cpu import ensure
from collections import defaultdict
d=Path(__file__).parent
b=Path('bin/stride')
a=(b/'compass-cpu.cpp').read_text()
p=(b/'waypoint2-cpu.cpp').read_text()
readable=Path('research/sources/former_names/solver_compass.cpp').read_text()
assert readable[readable.index('struct RNG'):]==p[p.index('struct RNG'):]
needle='if(!CPU_BUDGET)return double(clock()-CPU_START)/CLOCKS_PER_SEC;'
for src in (a,p):assert src.count(needle)==2
assert a==Path('versions/compact/compass.cpp').read_text().replace('if(!CPU_BUDGET)return wall;',needle)
v=defaultdict(list)
for tag,ref in [('diverge','compass'),('forkfresh','waypoint'),('leveltest','compass'),('verifygate','compass')]:
 ids=ensure(tag,tag)
 data=rows(tag)
 for f,i in ids.items():
  x,y=([data[k][f,j]for j in seeds]for k in ['tip',ref])
  assert min(x+y)>0
  delta=[a-b for a,b in zip(x,y)]
  v[i].append((st.mean(delta),min(x)-min(y),*delta))
assert len(v)==25 and all(len(y)==8 for y in v.values())
means={i:[st.mean(col)for col in zip(*v[i])]for i in v}
with (d/'tip_compass.csv').open('w',newline='')as f:
 w=csv.writer(f);w.writerow(['family','mean','min_seed',*seeds])
 for fam,a in sorted(means.items()):w.writerow([fam,*a])
 agg=list(map(sum,zip(*means.values())))
 w.writerow(['total',*agg])
 err=2.064*5*st.stdev(row[0]for row in means.values())
 count=[sum(row[0]*k>1e-7 for row in means.values())for k in [1,-1]]
 with (d/'combined_tip.csv').open('w',newline='') as dest:
  w=csv.writer(dest)
  w.writerow(['mean','worst',*seeds,'lo95','hi95','wins','losses'])
  w.writerow([*agg,agg[0]-err,agg[0]+err,*count])
 print('Four matched suites. Delta25',*(round(s,5)for s in agg),'95% family interval',round(agg[0]-err,5),round(agg[0]+err,5),'wins losses',count)
