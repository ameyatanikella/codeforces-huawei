#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
export D="$(cd ../../.. && pwd)/bin/v36_study" S=../../sources/former_names/solver_v27b.cpp
source low_power_check.sh
unset ROUTE_TL ROUTE_RNG
tag=excursion37
arms=(h0=excursion37:PATH37=0 h1=excursion37 h2=excursion37:PATH37=2 h3=excursion37:PATH37=3 h4=excursion37:PATH37=4 h5=excursion37:HOT37=1:COLD37=1 h6=excursion37:TRY37=1 h7=excursion37:STEPS37=32768 h8=excursion37:STEPS37=2048 h9=excursion37:BEGIN37=.59 ha=excursion37:SOFT37=.07 hb=excursion37:HOT37=2.25:COLD37=.58:STEPS37=16384)
if [[ "${1:-}" != '--dry' ]];then
 bash checkexcursion.sh asan >../v37/checkexcursion.log 2>&1
 test "$(grep -c '^Verified 2232 paths' ../v37/checkexcursion.log)" -eq 2
 tail -2 ../v37/checkexcursion.log
fi
python3 -u cftrial.py "$tag" 4729103689 731581 watchrotary watchearlier "${arms[@]}" --current --baseline v36d --siblings 2 "$@"
if [[ "${1:-}" == '--dry' ]];then exit 0;fi
python3 vs36d.py "$tag"
python3 countexcursion.py "$tag"
python3 response125.py "$tag:watchearlier"
python3 pairedc.py "$tag" --control watchearlier --arms h0 h1 h2 h3 h4 h5 h6 h7 h8 h9 ha hb --output "../v37/${tag}_watchearlier.csv"
python3 - <<'PY'
from factorc import analyze
analyze('excursion37',{'idle':[('h0','watchearlier')],'main':[('h1','h0')],'rollback':[('h1','h3')],'ladder':[('h1','h5')],'work':[('h4','h1')],'length':[('h7','h8')],'all':[('h6','h1')]})
PY
