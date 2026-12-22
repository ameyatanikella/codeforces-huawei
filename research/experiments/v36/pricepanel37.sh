#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
export D="$(cd ../../.. && pwd)/bin/v36_study" S=../../sources/former_names/solver_v27b.cpp
source low_power_check.sh
unset ROUTE_TL ROUTE_RNG
tag=prices37
arms=(g0=pricecost37 g1=price37:GAUGE=0 g2=price37 g3=price37:SCARCE=0:TILT=.18 g4=price37:TILT=0 g5=price37:GAUGE=2 g6=price37:GAUGE=3 g7=price37:GAUGE=4 g8=price37:GAUGE=5 g9=price37:GAUGE=6:ROTATE=1 ga=price37:TILT=-.12 gb=price37:SCARCE=-.45:TILT=0)
if [[ "${1:-}" != '--dry' ]];then
 bash checkprices.sh asan >../v37/checkprices.log 2>&1
 test "$(grep -c '^Verified .* complete paths' ../v37/checkprices.log)" -eq 2
 tail -2 ../v37/checkprices.log
fi
python3 -u cftrial.py "$tag" 3750164260 440739 watchrotary watchearlier "${arms[@]}" --current --baseline v36d --siblings 2 "$@"
if [[ "${1:-}" == '--dry' ]];then exit 0;fi
python3 vs36d.py "$tag"
python3 response125.py "$tag:watchearlier"
python3 pairedc.py "$tag" --control watchearlier --arms g0 g1 g2 g3 g4 g5 g6 g7 g8 g9 ga gb --output "../v37/${tag}_watchearlier.csv"
python3 - <<'PY'
from factorc import analyze
analyze('prices37',{'setup':[('g0','watchearlier')],'lookup':[('g1','g0')],'dual':[('g4','g1'),('g2','g3')],'pair':[('g2','g4'),('g3','g1')],'side':[('g5','g6')],'flip':[('g7','g5'),('g7','g6')],'sign':[('g2','ga'),('g4','gb')]})
PY
