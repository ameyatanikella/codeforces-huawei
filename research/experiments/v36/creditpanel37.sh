#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
export D="$(cd ../../.. && pwd)/bin/v36_study" S=../../sources/former_names/solver_v27b.cpp
source low_power_check.sh
unset ROUTE_TL ROUTE_RNG
tag=creditpath37
arms=(d0=credit37:HINT=0 d1=credit37 d2=credit37:READS=16 d3=credit37:READS=96 d4=credit37:GUIDANCE=1.8 d5=credit37:GUIDANCE=-.78 d6=credit37:HINT=2 d7=credit37:HINT=3 d8=credit37:HINT=4 d9=credit37:RECENT=1 da=credit37:GUIDANCE=0 db=credit37:PACE=.055:SCOPE=.32)
if [[ "${1:-}" != '--dry' ]];then
 bash checkcredit.sh asan >../v37/checkcredit.log 2>&1
 test "$(grep -c '^Verified .* paths through' ../v37/checkcredit.log)" -eq 2
 tail -2 ../v37/checkcredit.log
fi
python3 -u cftrial.py "$tag" 9143557189 478847 watchrotary watchearlier "${arms[@]}" --current --baseline v36d --siblings 2 "$@"
if [[ "${1:-}" == '--dry' ]];then exit 0;fi
python3 vs36d.py "$tag"
python3 countcredit.py "$tag"
python3 response125.py "$tag:watchearlier"
python3 pairedc.py "$tag" --control watchearlier --arms d0 d1 d2 d3 d4 d5 d6 d7 d8 d9 da db --output "../v37/${tag}_watchearlier.csv"
python3 - <<'PY'
from factorc import analyze
analyze('creditpath37',{'idle':[('da','d0')],'hint':[('d1','da')],'mode':[('d1','d6')],'adjacency':[('d1','d7')],'sign':[('d1','d5')],'support':[('d3','d2')],'history':[('d9','d1')],'uncertain':[('d8','d6')],'weight':[('d4','d1')]})
PY
