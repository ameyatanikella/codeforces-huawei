#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
export D="$(cd ../../.. && pwd)/bin/v36_study" S=../../sources/former_names/solver_v27b.cpp
source low_power_check.sh
unset ROUTE_TL ROUTE_RNG
tag=walklaw37
arms=(w0=walklaw37:PLMIX=0:PLTIME=0:PLLIVE=0 w1=walklaw37 w2=walklaw37:PLTIME=0 w3=walklaw37:PLTIME=1:PLMIX=0:PLLIVE=0 w4=walklaw37:PLLIVE=0:PLTIME=0 w5=walklaw37:PLBAND=.9 w6=walklaw37:PLFEE=.05 w7=walklaw37:PLFEE=.88 w8=walklaw37:PLTEMP=.063 w9=walklaw37:PLTEMP=.20 wa=walklaw37:PLDEG=14:PLPASS=2 wb=walklaw37:PLPASS=6:PLSTEP=.66)
if [[ "${1:-}" != '--dry' ]];then
 bash checkwalklaw.sh asan >../v37/checkwalklaw.log 2>&1
 test "$(grep -c '^Verified 120 distributions' ../v37/checkwalklaw.log)" -eq 2
 tail -2 ../v37/checkwalklaw.log
fi
python3 -u cftrial.py "$tag" 8130533069 140639 watchrotary watchearlier "${arms[@]}" --current --baseline v36d --siblings 2 "$@"
if [[ "${1:-}" == '--dry' ]];then exit 0;fi
python3 vs36d.py "$tag"
python3 response125.py "$tag:watchearlier"
python3 pairedc.py "$tag" --control watchearlier --arms w0 w1 w2 w3 w4 w5 w6 w7 w8 w9 wa wb --output "../v37/${tag}_watchearlier.csv"
python3 - <<'PY'
from factorc import analyze
analyze('walklaw37',{'idle':[('w0','watchearlier')],'new':[('w1','w0')],'static':[('w4','w0')],'time':[('w1','w2')],'live':[('w2','w4')],'beam':[('w5','w1')]})
PY
