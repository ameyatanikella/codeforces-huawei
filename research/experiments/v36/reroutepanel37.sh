#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
export D="$(cd ../../.. && pwd)/bin/v36_study" S=../../sources/former_names/solver_v27b.cpp
source low_power_check.sh
unset ROUTE_TL ROUTE_RNG
tag=reroute37
arms=(k0=reroute37:LOOP37=0 k1=reroute37 k2=reroute37:MAXCUT=3:MINCUT=3 k3=reroute37:MINCUT=3 k4=reroute37:MINCUT=7 k5=reroute37:WAY37=0 k6=reroute37:WAY37=1 k7=reroute37:LANE37=18:MAXCUT=9 k8=reroute37:CLOSE37=4:RANGE37=60 k9=reroute37:MAXCUT=31:LOOP37=32768 ka=reroute37:WOBBLE37=.7 kb=reroute37:LANE37=5:MAXCUT=9:LOOP37=4096)
if [[ "${1:-}" != '--dry' ]];then
 bash checkreroute.sh asan >../v37/checkreroute.log 2>&1
 test "$(grep -c '^Verified 76320 simultaneous exchanges' ../v37/checkreroute.log)" -eq 2
 tail -2 ../v37/checkreroute.log
fi
python3 -u cftrial.py "$tag" 7244531350 918324 watchrotary watchearlier "${arms[@]}" --current --baseline v36d --siblings 2 "$@"
if [[ "${1:-}" == '--dry' ]];then exit 0;fi
python3 vs36d.py "$tag"
python3 countreroute.py "$tag"
python3 response125.py "$tag:watchearlier"
python3 pairedc.py "$tag" --control watchearlier --arms k0 k1 k2 k3 k4 k5 k6 k7 k8 k9 ka kb --output "../v37/${tag}_watchearlier.csv"
python3 - <<'PY'
from factorc import analyze
analyze('reroute37',{'idle':[('k0','watchearlier')],'main':[('k1','k0')],'depth':[('k3','k2')],'exclusive':[('k1','k3')],'direction':[('k5','k6')],'larger':[('k4','k1')]})
PY
