#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
export D="$(cd ../../.. && pwd)/bin/v36_study" S=../../sources/former_names/solver_v27b.cpp
source low_power_check.sh
unset ROUTE_TL ROUTE_RNG
tag=shuttle37
arms=(s0=shuttle37:SHPERIOD=0 s1=shuttle37 s2=shuttle37:SHORIENT=0 s3=shuttle37:SHORIENT=1 s4=shuttle37:SHBAR=0 s5=shuttle37:SHBLOCK=0 s6=shuttle37:SHSPAN=63:SHREACH=24:SHPERIOD=16384 s7=shuttle37:SHBLOCK=1:SHSPAN=55 s8=shuttle37:SHHEAT=.01:SHSTART=.6 s9=shuttle37:SHPERIOD=4096:SHSPAN=32:SHREACH=9 sa=shuttle37:SHBIAS=0 sb=shuttle37:SHHEAT=.73)
if [[ "${1:-}" != '--dry' ]];then
 bash checkshuttle.sh asan >../v37/checkshuttle.log 2>&1
 test "$(grep -c '^Verified 3120 corridor searches' ../v37/checkshuttle.log)" -eq 2
 tail -2 ../v37/checkshuttle.log
fi
python3 -u cftrial.py "$tag" 9037254791 650825 watchrotary watchearlier "${arms[@]}" --current --baseline v36d --siblings 2 "$@"
if [[ "${1:-}" == '--dry' ]];then exit 0;fi
python3 vs36d.py "$tag"
python3 countshuttle.py "$tag"
python3 response125.py "$tag:watchearlier"
python3 pairedc.py "$tag" --control watchearlier --arms s0 s1 s2 s3 s4 s5 s6 s7 s8 s9 sa sb --output "../v37/${tag}_watchearlier.csv"
python3 - <<'PY'
from factorc import analyze
analyze('shuttle37',{'idle':[('s0','watchearlier')],'main':[('s1','s0')],'orientation':[('s2','s3')],'optimize':[('s1','s4')],'anchor':[('s1','s5')],'random':[('sa','s1')],'heat':[('sb','s1')]})
PY
