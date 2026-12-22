from pathlib import Path
src=Path('research/sources/former_names/solver_v38_original.cpp').read_text()
D=Path(__file__).parent
def change(a,b,s=''):
 global src
 i=src.index(a);j=src.index(b,i)
 src=src[:i]+s+src[j:]
change('struct LinkHistory{','static inline bool fourPrec')
change('static double estimateT0','static State BEST;')
change('static void budgetPhase','static void polish(')
change('static void mergeChains','static void frontierSearch', (D/'core.inc').read_text()+'\n')
change('   for(int pass=0;pass<8&&cur.cost>B','  State s=BEST.p.empty()?cur:BEST;','''  }
  offerBest(cur);
  static RouteBeam rb;
  rb.solve(cur,rng,TL*.945);
''')
src=src.replace('Multi-Agent Collaboration Routing v38.','Full-prefix beam.')
assert 'anneal(' not in src and 'chainStep(' not in src
Path('research/sources/former_names/solver_freeprefix.cpp').write_text(src)
print(len(src))
