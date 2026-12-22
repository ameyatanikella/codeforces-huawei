#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
source low_power_check.sh
export D="$(cd ../../.. && pwd)/bin/v36_study" S=../../sources/former_names/solver_v27b.cpp
unset ROUTE_TL ROUTE_RNG
arms=(watchrotary watchearlier watchmatch37 watchshared37 watchmeet37 watchmatch37a watchmatch37b watchshared37a)
tag=work37
python3 -u cftrial.py "$tag" 3620101017 123793 "${arms[@]}" --baseline watchrotary --siblings 2
python3 response125.py "$tag:watchrotary"
python3 action37.py "$tag"
for ref in v36d v27b watchrotary watchearlier;do
 python3 pairedc.py "$tag" --control "$ref" --arms "${arms[@]:2}" --output "../v37/${tag}_${ref}.csv"
done
