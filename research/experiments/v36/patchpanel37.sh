#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
export D="$(cd ../../.. && pwd)/bin/v36_study" S=../../sources/former_names/solver_v27b.cpp
source low_power_check.sh
unset ROUTE_TL ROUTE_RNG
tag=patchroute37
arms=(p0=patchroute37:PAFREQ=0 p1=patchroute37 p2=patchroute37:PAIRS=1 p3=patchroute37:PAIRS=3 p4=patchroute37:PAIRS=2:PAKIND=2 p5=patchroute37:PAIRS=3:PAKIND=2 p6=patchroute37:PAKIND=1 p7=patchroute37:PALIST=3 p8=patchroute37:PAFREQ=16384 p9=patchroute37:PAFREQ=4096 pa=patchroute37:PAHEAT=.3 pb=patchroute37:PAHEAT=1.8)
if [[ "${1:-}" != '--dry' ]];then
 bash checkpatch.sh asan >../v37/checkpatch.log 2>&1
 test "$(grep -c '^Verified 20880 proposals' ../v37/checkpatch.log)" -eq 2
 tail -2 ../v37/checkpatch.log
fi
python3 -u cftrial.py "$tag" 2201645740 689242 watchrotary watchearlier "${arms[@]}" --current --baseline v36d --siblings 2 "$@"
if [[ "${1:-}" == '--dry' ]];then exit 0;fi
python3 vs36d.py "$tag"
python3 countpatch.py "$tag"
python3 response125.py "$tag:watchearlier"
python3 pairedc.py "$tag" --control watchearlier --arms p0 p1 p2 p3 p4 p5 p6 p7 p8 p9 pa pb --output "../v37/${tag}_watchearlier.csv"
python3 - <<'PY'
from factorc import analyze
analyze('patchroute37',{'idle':[('p0','watchearlier')],'main':[('p1','p0')],'uniform':[('p6','p1')],'twovs4':[('p2','p4')],'6vs4':[('p5','p4')],'mixed':[('p3','p1')],'heat':[('pb','pa')],'time':[('p9','p8')]})
PY
