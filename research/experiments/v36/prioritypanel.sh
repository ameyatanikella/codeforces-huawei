#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
export D="$(cd ../../.. && pwd)/bin/v36_study" S=../../sources/former_names/solver_v27b.cpp
source low_power_check.sh
unset ROUTE_TL ROUTE_RNG
tag=priority37
arms=(l0=priority37:POWER37=-1 l1=priority37 l2=priority37:POWER37=.55 l3=priority37:POWER37=1.37 l4=priority37:POWER37=0 l5=priority37:LIFT37=5 l6=priority37:LIFT37=5:DIR37=0 l7=priority37:LIFT37=5:DIR37=2 l8=priority37:LIFT37=5:DIR37=3 l9=priority37:LIFT37=6:JUMP37=3 la=priority37:POWER37=-1:LIFT37=5 lb=priority37:ACT37=.54:POWER37=1.16)
if [[ "${1:-}" != '--dry' ]];then
 bash checkpriority.sh asan >../v37/checkpriority.log 2>&1
 test "$(grep -c '^Verified 70 rank lists' ../v37/checkpriority.log)" -eq 2
 tail -2 ../v37/checkpriority.log
fi
python3 -u cftrial.py "$tag" 3143812097 265341 watchrotary watchearlier "${arms[@]}" --current --baseline v36d --siblings 2 "$@"
if [[ "${1:-}" == '--dry' ]];then exit 0;fi
python3 vs36d.py "$tag"
python3 countpriority.py "$tag"
python3 response125.py "$tag:watchearlier"
python3 pairedc.py "$tag" --control watchearlier --arms l0 l1 l2 l3 l4 l5 l6 l7 l8 l9 la lb --output "../v37/${tag}_watchearlier.csv"
python3 - <<'PY'
from factorc import analyze
analyze('priority37',{'idle':[('l0','watchearlier')],'ranks':[('l1','l0')],'go':[('l5','l1')],'persist':[('l5','l6')],'reverse':[('l5','l7')],'walk':[('l5','l8')]})
PY
