#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
source low_power_check.sh
unset ROUTE_TL ROUTE_RNG
p=../../tools/cf_local.py
tag=shh36c
python3 candidatec.py --verify
python3 "$p" run v36 v36b v36c --inputs ../research_v20/bench_shadow_holdout --mode release --engine project --tag "$tag" --shuffle 927461 --workers 2 || test -s "$D/../cf_local/runs/$tag/checksums.json"
python3 "$p" verify "$tag" --engine project --workers 2
for ref in v20 v27b v36 v36b;do python3 pairedc.py "$tag" --control "$ref" --arms v36c;done
python3 fixedpanel.py v36c "$tag" --dest cfstat/shh36c_validation
