#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
export D="$(cd ../../.. && pwd)/bin/v36_study" S=../../sources/former_names/solver_v27b.cpp
source low_power_check.sh
unset ROUTE_TL ROUTE_RNG
tag=reflection37
arms=(f0=reflect37:TURNS=0 f1=reflect37:TURNS=1:BEFORE=1:FROM=0 f2=reflect37:TURNS=2:FROM=0 f3=reflect37:TURNS=2:FROM=0:BEFORE=1 f4=reflect37 f5=reflect37:BEFORE=1 f6=reflect37:TURNS=11 f7=reflect37:TURNS=11:BEFORE=1 f8=reflect37:TURNS=3:FROM=.35 f9=reflect37:FREEZE=28 fa=reflect37:FREEZE=75 fb=reflect37:TURNS=4:FROM=.55)
if [[ "${1:-}" != '--dry' ]];then
 bash checkreflect.sh asan >../v37/checkreflect.log 2>&1
 test "$(grep -c '^Verified 2016 reversals' ../v37/checkreflect.log)" -eq 2
 tail -2 ../v37/checkreflect.log
fi
python3 -u cftrial.py "$tag" 1504798413 532809 watchrotary watchearlier "${arms[@]}" --current --baseline v36d --siblings 2 "$@"
if [[ "${1:-}" == '--dry' ]];then exit 0;fi
python3 vs36d.py "$tag"
python3 countreflect.py "$tag"
python3 response125.py "$tag:watchearlier"
python3 pairedc.py "$tag" --control watchearlier --arms f0 f1 f2 f3 f4 f5 f6 f7 f8 f9 fa fb --output "../v37/${tag}_watchearlier.csv"
python3 - <<'PY'
from factorc import analyze
analyze('reflection37',{'idle':[('f0','watchearlier')],'reverse':[('f1','f0')],'late':[('f2','f3'),('f4','f5'),('f6','f7')],'frequent':[('f6','f4'),('f7','f5')],'alternate':[('f2','f0'),('f3','f0'),('f4','f0'),('f5','f0')],'feedback':[('f9','f0'),('fa','f0')]})
PY
