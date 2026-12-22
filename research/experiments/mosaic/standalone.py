from pathlib import Path
import re
for name in ('split','tile','treecut'):
 s=Path('bin/mosaic/'+name+'.cpp').read_text()
 if name=='treecut':
  a=s.index('   double cutoff=.82;')
  b=s.index('  State s=BEST.p.empty()?cur:BEST;',a)
  s=s[:a]+'''   cutTree.optimize(cur,rng,TL*.953);
  }
'''+s[b:]
  s=s[:s.index('static void anneal(')]+s[s.index('static void polish('):]
 s=s.replace('Multi-Agent Collaboration Routing v38.',name+' global optimizer.')
 d=Path('research/sources/former_names/solver_mosaic_'+name+'.cpp')
 assert not d.exists() or s==d.read_text()
 d.write_text(s)
