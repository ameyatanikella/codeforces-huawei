"""Reuse the v27b invariant harness against the new repair kernel."""
from pathlib import Path
import os
base=Path(os.environ['D'])
s=Path('../../sources/former_names/solver_v35b.cpp').read_text()
def change(a,b):
 global s
 assert s.count(a)==1,a
 s=s.replace(a,b)
change(' int old=w.before(m);',' ++attemptedLevel[testDepth-depth];int old=w.before(m);')
change('applyMove(s,h);w.update(s,h,p);return true;','++acceptedLevel[testDepth-depth];applyMove(s,h);w.update(s,h,p);return true;')
(base/'tested.inc').write_text(s)
v=Path('../v27/verifyfast.cpp').read_text().replace('"instrumented_fast.inc"','"tested.inc"')
(base/'verify.cpp').write_text(v)
v=v.replace('int main(){',Path('check_dp.inc').read_text()+'\nint main(){').replace(' RNG g(217139);',' projectionCheck();\n RNG g(217139);')
(base/'verify.cpp').write_text(v)
