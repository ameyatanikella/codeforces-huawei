#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
export D="$(cd ../../.. && pwd)/bin/v36_study" S=../../sources/former_names/solver_v27b.cpp
source low_power_check.sh
unset ROUTE_TL ROUTE_RNG
tag=queues37
arms=(q0=interleave37:PERIOD=0 q1=interleave37:GROUP=0 q2=interleave37:GROUP=1 q3=interleave37:GROUP=2 q4=interleave37:GROUP=3 q5=interleave37:GROUP=4 q6=interleave37:PERIOD=8192:PIECES=11 q7=interleave37:GROUP=3:PERIOD=16384:SPAN=29:PIECES=13 q8=interleave37:TRACKS=4:PERIOD=16384:PIECES=14:NOISE=.18 q9=interleave37:TRACKS=6:PERIOD=65536:PIECES=16:NOISE=.23 qa=interleave37:TRACKS=5:PERIOD=32768:PIECES=15:NOISE=.02:START=.58 qb=interleave37:SPAN=85:PIECES=19:PERIOD=65536:NOISE=.3)
if [[ "${1:-}" != '--dry' ]];then test "$(grep -c 'Verified 2500 queue programs' ../v37/checkweave.log)" -eq 2;fi
python3 -u cftrial.py "$tag" 8574928013 184633 v37=frozen37 watchrotary watchearlier watchmatch37 "${arms[@]}" --baseline watchearlier --siblings 2 "$@"
if [[ "${1:-}" == '--dry' ]];then exit 0;fi
python3 response125.py "$tag:watchearlier"
python3 countweave.py "$tag"
for ref in watchearlier v36d watchmatch37 v37 v27b;do
 python3 pairedc.py "$tag" --control "$ref" --arms q0 q1 q2 q3 q4 q5 q6 q7 q8 q9 qa qb --output "../v37/${tag}_${ref}.csv"
done
