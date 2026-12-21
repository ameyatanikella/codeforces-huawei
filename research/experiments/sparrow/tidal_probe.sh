set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
python3 "$D"/tidal.py
bash "$D"/compile.sh tidal
base='kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min spoonbill_min'
SEED=8857233 PANEL=1,2,3,5,6,7,9,10,11,14,17,18,20,22,23,24,25 python3 "$D"/bench.py tidalCheck @"$B"/broad 0 .84 $base tidal:8192 tidal:8193 tidal:8194 tidal:8195 tidal:8203 tidal:8211 tidal:8227 tidal:8259 tidal:8323 tidal:8451 tidal:8707
python3 "$D"/tidal_results.py tidalCheck
