#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
export D="$(cd ../../.. && pwd)/bin/v36_study" S=../../sources/former_names/solver_v27b.cpp
source low_power_check.sh
unset ROUTE_TL ROUTE_RNG
x=../../tools/cf_local.py
tag=primary37smoke
python3 referencecheck37.py
if [[ ! -s "$D/../cf_local/runs/$tag/checksums.json" ]];then
 python3 "$x" run v37 --tag "$tag" --inputs ../../tests/ex --mode release --workers 1
fi
python3 "$x" verify "$tag" --workers 1
python3 "$x" summary "$tag"
python3 - <<'PY'
from cftrial import read_panel
p,rr=read_panel('primary37smoke')
assert p['baseline']=='v36d'
assert {r['arm']for r in rr}=={'v36d','v37','v20','v27b'}
assert len(rr)==8 and all(r['status']=='OK'for r in rr)
print('Reference and secondary controls verified')
PY
