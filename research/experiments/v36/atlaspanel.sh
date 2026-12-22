#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
export D="$(cd ../../.. && pwd)/bin/v36_study" S=../../sources/former_names/solver_v27b.cpp
source low_power_check.sh
unset ROUTE_TL ROUTE_RNG
tag=atlas37
arms=(a0=atlas37:ARCGAIN=0:ARLEARN=0 a1=atlas37 a2=atlas37:ARLEARN=0 a3=atlas37:ARCGAIN=0 a4=atlas37:ARCOST=0 a5=atlas37:ARCOST=.6 a6=atlas37:ARSTYLE=1 a7=atlas37:ARSTYLE=2 a8=atlas37:ARSTYLE=3 a9=atlas37:ARBAND=1.2 aa=atlas37:ARCGAIN=.4:ARLEARN=.34 ab=atlas37:ARCGAIN=1.5:ARTILT=.62:ARLEARN=2.5)
if [[ "${1:-}" != '--dry' ]];then
 bash checkresidual.sh asan >../v37/checkresidual.log 2>&1
 test "$(grep -c '^Verified .* forced edges' ../v37/checkresidual.log)" -eq 2
 tail -2 ../v37/checkresidual.log
fi
python3 -u cftrial.py "$tag" 6604201707 987120 watchrotary watchearlier "${arms[@]}" --current --baseline v36d --siblings 2 "$@"
if [[ "${1:-}" == '--dry' ]];then exit 0;fi
python3 vs36d.py "$tag"
python3 response125.py "$tag:watchearlier"
python3 pairedc.py "$tag" --control watchearlier --arms a0 a1 a2 a3 a4 a5 a6 a7 a8 a9 aa ab --output "../v37/${tag}_watchearlier.csv"
python3 - <<'PY'
from factorc import analyze
analyze('atlas37',{'idle':[('a0','watchearlier')],'new':[('a1','a0')],'lists':[('a2','a0')],'online':[('a3','a0')],'tax':[('a1','a4')],'beam':[('a9','a1')]})
PY
