#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
export D="$(cd ../../.. && pwd)/bin/v36_study" S=../../sources/former_names/solver_v27b.cpp
bash shortlist37.sh crown37
test "$(tail -1 ../v37/crown37_proof.log)" = 'Panel candidate passed'
python3 - <<'PY'
from cftrial import Toolchain,run,verify,OUT,RESEARCH
from verified37 import sources
from pathlib import Path
tag='crown37examples'
tc=Toolchain('project','20')
arms=[str(Path('release',p+'.cpp').resolve())for p in ['v36c','v36d']]
arms+=[str(Path('../v37/release/v37b.cpp').resolve()),str(sources('crown37')[2].resolve())]
tests=RESEARCH/'tests/ex'
if not (OUT/'runs'/tag).exists():
    v=run(tc,arms,tests,tag,'release',2,shuffle=99142,baseline='v36d')
    assert len(v)==12 and all(x['status']=='OK' for x in v)
verify(tc,tag,2,tests)
PY
