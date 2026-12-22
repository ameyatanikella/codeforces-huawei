#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
export D="$(cd ../../.. && pwd)/bin/v36_study" S=../../sources/former_names/solver_v27b.cpp
source low_power_check.sh
unset ROUTE_TL ROUTE_RNG
tag=ordinal37
arms=(o0=ordinal37:ORDBLEND=0 o1=ordinal37 o2=ordinal37:ORDDAG=0 o3=ordinal37:ORDRANK=0 o4=ordinal37:ORDCHARGE=0 o5=ordinal37:ORDCHARGE=.5 o6=ordinal37:ORDBLEND=2 o7=ordinal37:ORDSTEPS=4 o8=ordinal37:ORDSTEPS=32 o9=ordinal37:ORDRATE=2 oa=ordinal37:ORDRATE=.4 ob=ordinal37:ORDCHARGE=0:ORDBLEND=1.5)
if [[ "${1:-}" != '--dry' ]];then
 bash checkordinal.sh asan >../v37/checkordinal.log 2>&1
 test "$(grep -c '^Verified .* schedules' ../v37/checkordinal.log)" -eq 2
 tail -2 ../v37/checkordinal.log
fi
python3 -u cftrial.py "$tag" 7318965158 524611 watchrotary watchearlier "${arms[@]}" --current --baseline v36d --siblings 2 "$@"
if [[ "${1:-}" == '--dry' ]];then exit 0;fi
python3 vs36d.py "$tag"
python3 response125.py "$tag:watchearlier"
python3 pairedc.py "$tag" --control watchearlier --arms o0 o1 o2 o3 o4 o5 o6 o7 o8 o9 oa ob --output "../v37/${tag}_watchearlier.csv"
python3 - <<'PYEND'
from factorc import analyze
analyze('ordinal37',{'setup':[('o0','watchearlier')],'both':[('o1','o0')],'ranks':[('o1','o3'),('o2','o0')],'edges':[('o1','o2'),('o3','o0')],'slack':[('o1','o4')],'steps':[('o8','o7')]})
PYEND
