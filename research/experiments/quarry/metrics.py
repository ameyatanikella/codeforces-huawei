from pathlib import Path
import statistics as st,sys,collections
rows=collections.defaultdict(list)
for p in (Path('bin/quarry')/sys.argv[1]).glob('*.log'):
 for s in p.read_text().splitlines():
  if s.startswith('stats '):rows[p.stem.split('_')[0]].append(list(map(float,s.split()[1:])))
print('strategy   n  depth unique reach  arcs   time   overflow  end')
for k,r in sorted(rows.items()):print('%-9s %2d'%(k,len(r)),*['%6.3f'%st.mean(a) for a in zip(*r)])
