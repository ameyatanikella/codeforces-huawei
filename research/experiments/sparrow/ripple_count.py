"""Recover the two close counters from the logged samples themselves."""
from pathlib import Path
import struct,sys,collections
b=Path('bin/sparrow')
for t in sys.argv[1:]:
 c=collections.Counter()
 for f in (b/t).glob('*_ripple.samples'):
  g=collections.Counter()
  ln=next(v for v in f.with_suffix('.log').read_text().splitlines()if v.startswith('ripple '))
  steps,total,checked,old,other=map(int,ln.split()[1:])
  for selected,closed in struct.iter_unpack('<ff288x',f.read_bytes()):
   assert selected in (0.,1.)and closed in (0.,1.)
   g[int(selected),int(closed)]+=1
  assert sum(g.values())==total and g[1,0]+g[1,1]==checked and g[0,1]==other and old in (0,g[1,1])
  c.update(g)
 print(t,'compared',c[1,0]+c[1,1],'live closes',c[1,1],'other',c[0,0]+c[0,1],'other closes',c[0,1])
