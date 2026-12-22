from pathlib import Path
import re
p=Path('bin/mosaic/projection.cpp').read_text()
p=p.replace('double b0=BEST_F;','').replace('if(getenv("TWICE"))net.solve','net.solve').replace('int band=atoi(envs("BAND","48")),stride=atoi(envs("STRIDE","1"));','constexpr int band=32,stride=1;')
p=p.replace('      double mid=BEST_F;','')
p=re.sub('      fprintf\\(stderr,"project .*','',p)
p=p.replace('Multi-Agent Collaboration Routing v38.', 'Projected bands from one trajectory.')
p=p.replace('      constexpr int band','      // Stable sorting by incumbent bands creates new reachable prefix sets.\n      constexpr int band')
dest=Path('research/sources/former_names/solver_mosaic.cpp')
assert not dest.exists() or p==dest.read_text()
dest.write_text(p)
