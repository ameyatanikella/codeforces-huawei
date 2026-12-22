#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
export D="$(cd ../../.. && pwd)/bin/v36_study" S=../../sources/former_names/solver_v27b.cpp
source low_power_check.sh
unset ROUTE_TL ROUTE_RNG
tag=racebudget37
arms=(r1=race37:TRYCOUNT=1 rc=race37:TRYCOUNT=1:TRYMODE=3 r2=race37 r3=race37:TRYMODE=0 r4=race37:TRYCOUNT=4 r5=race37:TRYCOUNT=10 r6=race37:TRYSHARE=.72 r7=race37:TRYSHARE=.72:TRYMODE=2 r8=race37:TRYCOUNT=3 r9=race37:TRYMODE=3)
python3 -u cftrial.py "$tag" 8351980274 820470 watchrotary watchearlier "${arms[@]}" --current --baseline v36d --siblings 2 "$@"
if [[ "${1:-}" == '--dry' ]];then exit 0;fi
python3 vs36d.py "$tag"
python3 race_report37.py "$tag"
