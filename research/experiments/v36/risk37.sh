#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
export D="$(cd ../../.. && pwd)/bin/v36_study" S=../../sources/former_names/solver_v27b.cpp
source low_power_check.sh
unset ROUTE_TL ROUTE_RNG
tag=risk37
arms=(ra=risk37:BREAKS=0 rb=risk37:BREAKS=1 rc=risk37:BREAKS=2 rd=risk37:BREAKS=3 re=risk37:BREAKS=7 rf=risk37:BREAKS=3:PAIRMODEL=1 rg=risk37:BREAKS=1:DROPFACTOR=.45 rh=risk37:BREAKS=1:PAIRMODEL=2 ri=risk37:BREAKS=11 rj=risk37:BREAKS=1:AGEWEIGHT=0 rk=risk37:BREAKS=3:AGEWEIGHT=-.36 rl=risk37:BREAKS=2:SPREAD=.32)
python3 -u cftrial.py "$tag" 1736294085 391857 v37=frozen37 watchrotary watchearlier watchmatch37 "${arms[@]}" --baseline v36d --siblings 2 "$@"
if [[ "${1:-}" == '--dry' ]];then exit 0;fi
python3 response125.py "$tag:watchearlier"
for ref in v36d watchearlier watchmatch37 v37 v27b;do
 python3 pairedc.py "$tag" --control "$ref" --arms ra rb rc rd re rf rg rh ri rj rk rl --output "../v37/${tag}_${ref}.csv"
done
python3 - <<'PY'
from factorc import analyze
analyze('risk37',{'cost':[('ra','watchearlier')],'weak':[('rb','ra'),('rd','rc')],'cuts':[('rc','ra'),('rd','rb')],'combined':[('rd','ra')],'joint':[('rf','rd')],'mix':[('rg','rb')],'count':[('rh','rb')],'active':[('ri','rd')],'novel':[('rj','rb')],'target':[('rl','rc')]})
PY
