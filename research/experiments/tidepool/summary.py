from pathlib import Path
import sys,csv,statistics as st
from collections import defaultdict
from paired_cpu import compare
from four import seeds
d=Path(__file__).parent
groups=defaultdict(list)
for tag in 'link1 lap2 link2 extension distinct creektest discover relaytest fixcourse helmsman anchorcheck invoice learned shorecheck draws'.split():
 p=d/(tag+'.csv')
 if not p.exists():continue
 rows=list(csv.DictReader(p.open()))
 arms=set(r['arm']for r in rows)
 if len(rows)!=200*len(arms):continue
 for arm in arms-{'eddy','tempo','proof'}:
  for ref in ['eddy','tempo','spinnaker']:
   if ref==arm or ref not in arms:continue
   groups[arm,ref].append((tag,tag))
with (d/'cohorts.csv').open('w',newline='')as f:
 w=csv.writer(f);w.writerow(['solver','panels','control','mean25','minima25',*seeds,'lo','hi','low_omit_one','high_omit_one','wins','losses'])
 for (arm,ref),pan in sorted(groups.items()):
  stats=compare(pan,arm,[ref]);w.writerow(stats)
  if arm=='spinnaker':print(*stats)
