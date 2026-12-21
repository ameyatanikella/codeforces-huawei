#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
source low_power_check.sh
unset ROUTE_TL ROUTE_RNG
p=../../tools/cf_local.py
tag=shh36d
python3 send36d.py --verify
if [ ! -s "$D/../cf_local/runs/$tag/checksums.json" ]; then
  python3 "$p" run v36 v36b release/v36c.cpp release/v36d.cpp --inputs ../research_v20/bench_shadow_holdout --mode release --engine project --tag "$tag" --shuffle 562893 --workers 2 || test -s "$D/../cf_local/runs/$tag/checksums.json"
fi
python3 "$p" verify "$tag" --engine project --workers 2
for ref in v20 v27b v36 v36b v36c;do python3 pairedc.py "$tag" --control "$ref" --arms v36d;done
python3 fixedpanel.py v36d "$tag" --refs v27b v36c v36 v36b v20 --dest cfstat/shh36d_validation
