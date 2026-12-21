"""Score public inputs with the exact unscaled project binaries before the full panel."""
from cftrial import Toolchain,run,verify,OUT,RESEARCH
from verified37 import sources
from pathlib import Path
tag='maps37examples'
tc=Toolchain('project','20')
arms=[str(Path('release',p+'.cpp').resolve())for p in ['v36c','v36d']]
arms+=[str(sources(a)[2].resolve())for a in ('equator37','stride37','together37')]
tests=RESEARCH/'tests/ex'
if not (OUT/'runs'/tag).exists():
    v=run(tc,arms,tests,tag,'release',2,shuffle=138006,baseline='v36d')
    assert len(v)==14 and all(x['status']=='OK' for x in v)
verify(tc,tag,2,tests)
