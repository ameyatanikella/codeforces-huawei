"""Price the current breach at both endpoints of a new join, not
only the price of the missing alternatives. Use the measured penalty
already charged by anneal. The final test still uses the full bill."""
from pathlib import Path
s=Path('research/sources/former_names/solver_tempo.cpp').read_text()
a='  if(z<low)g=k,low=z;'
assert s.count(a)==1
s=s.replace(a,'''  // A cut that releases either displaced endpoint can recover
  // the corresponding window penalty as well as its link deficit.
  if(w.total)z-=pressure*(w.D[k-1]+w.D[k]);
'''+a)
Path('bin/stride/pier.cpp').write_text(s)
