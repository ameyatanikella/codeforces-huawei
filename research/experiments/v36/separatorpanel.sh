#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
export D="$(cd ../../.. && pwd)/bin/v36_study" S=../../sources/former_names/solver_v27b.cpp
source low_power_check.sh
unset ROUTE_TL ROUTE_RNG
tag=separator37
arms=(x0=separator37:STEP4=0 x1=separator37 x2=separator37:OUTER4=1 x3=separator37:RULE4=0 x4=separator37:RULE4=2 x5=separator37:STEP4=1024 x6=separator37:SPAN4=14:STEP4=2048 x7=separator37:SPAN4=60:OUTER4=14:STEP4=8192 x8=separator37:TEMP4=.04:FROM4=.53 x9=separator37:TEMP4=.6:FROM4=.15:TO4=.7)
if [[ "${1:-}" != '--dry' ]];then
 bash checkseparator.sh asan >../v37/checkseparator.log 2>&1
 test "$(grep -c '^Verified 6800 four-run searches' ../v37/checkseparator.log)" -eq 2
 tail -2 ../v37/checkseparator.log
fi
python3 -u cftrial.py "$tag" 9237214381 651715 watchrotary watchearlier "${arms[@]}" --current --baseline v36d --siblings 2 "$@"
if [[ "${1:-}" == '--dry' ]];then exit 0;fi
python3 vs36d.py "$tag"
python3 countseparator.py "$tag"
python3 response125.py "$tag:watchearlier"
python3 pairedc.py "$tag" --control watchearlier --arms x0 x1 x2 x3 x4 x5 x6 x7 x8 x9 --output "../v37/${tag}_watchearlier.csv"
python3 - <<'PY'
from factorc import analyze
analyze('separator37',{'idle':[('x0','watchearlier')],'main':[('x1','x0')],'joint':[('x1','x2')],'target':[('x1','x3')],'history':[('x4','x1')],'often':[('x5','x1')]})
PY
