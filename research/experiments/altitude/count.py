import sys,statistics as st,collections
from pathlib import Path
r=collections.defaultdict(list)
for p in Path('bin/altitude',sys.argv[1]).glob('*.log'):
 for x in p.read_text().splitlines():
  if x.startswith('cycles'):r[p.name.split('_')[0]].append(tuple(map(int,x.split()[1:])))
for arm,rows in r.items():print(arm,len(rows),[round(st.mean(l))for l in zip(*rows)])
