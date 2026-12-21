#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
source low_power_check.sh
unset ROUTE_TL ROUTE_RNG
p=../../tools/cf_local.py
tag=shh36d_serial
python3 send36d.py --verify
python3 candidatec.py earlier
if [ ! -s "$D/../cf_local/runs/$tag/checksums.json" ]; then
 python3 "$p" run v36 v36b release/v36c.cpp release/v36d.cpp "$D/candidatec/earlier.cpp" --inputs ../research_v20/bench_shadow_holdout --mode release --engine project --tag "$tag" --shuffle 631425 --workers 1 || test -s "$D/../cf_local/runs/$tag/checksums.json"
fi
python3 "$p" verify "$tag" --engine project --workers 1
for ref in v20 v27b v36c;do python3 pairedc.py "$tag" --control "$ref" --arms v36d earlier;done
python3 pairedc.py "$tag" --control v36d --arms earlier
python3 fixedpanel.py v36d "$tag" --refs v27b v36c v20 --dest cfstat/shh36d_serial_validation
python3 readout36d.py --extra compact02:rotary:blue2:compact02 serial:v36d:v36c:shh36d_serial
python3 timecheck122.py
