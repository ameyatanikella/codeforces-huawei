from pathlib import Path
D=Path(__file__).parent
s=Path('research/sources/former_names/solver_freeprefix.cpp').read_text()
s=s[:s.index('// Full prefix optimization')]+(D/'guide.inc').read_text()+s[s.index('static void frontierSearch'):]
s=s.replace('static RouteBeam rb;', 'static PriceWalk rb;').replace('Full-prefix beam.', 'Guided path search.')
Path('research/sources/former_names/solver_pricewalk.cpp').write_text(s)
