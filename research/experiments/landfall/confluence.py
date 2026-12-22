from pricepath import *
# The two independently frozen changes modify disjoint parts of anneal().
eddy=Path('research/sources/former_names/solver_eddy.cpp').read_text()
assert elastic(base)==Path('research/sources/former_names/solver_tidal.cpp').read_text()
save('estuary',elastic(eddy))
