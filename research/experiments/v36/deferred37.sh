#!/bin/bash
# Resume the independent diagnostics after the user-requested compact builds.
set -u
cd "$(dirname "$0")"
export D="$(cd ../../.. && pwd)/bin/v36_study" S=../../sources/former_names/solver_v27b.cpp
export WORKERS=${WORKERS:-6}
unset ROUTE_TL ROUTE_RNG
function research_panel {
 local log=$1 lab=$2
 shift 2
 if [[ -e "$D/../cf_local/runs/$lab/checksums.json" ]]; then echo "$lab complete";return;fi
 echo "$(date -u) $lab"
 python3 guard37.py bash "$@" >"../v37/$log.log" 2>&1
 local code=$?
 echo "$(date -u) $lab exited $code"
 tail -3 "../v37/$log.log"|cut -c1-147
}
research_panel det37 det37first det37.sh first
research_panel guide37 suffix37first suffix37.sh first
research_panel reflect37_retry reflection37 reflectionpanel.sh
research_panel atlas37 atlas37 atlaspanel.sh
research_panel walklaw37 walklaw37 walkpanel37.sh
research_panel priority37 priority37 prioritypanel.sh
