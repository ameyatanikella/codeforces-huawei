set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
python3 "$D"/cadence.py
bash "$D"/compile.sh cadence
base='kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min gallinule_min'
SEED=3972493 PANEL=1,2,3,5,6,7,9,10,11,14,17,18,20,22,23,24,25 python3 "$D"/bench.py cadenceCheck @"$B"/broad 2 1.82 $base cadence:0 cadence:1 cadence:2 cadence:5 cadence:6 cadence:9 cadence:10 cadence:17 cadence:18 cadence:33 cadence:34 cadence:65 cadence:128 cadence:129 cadence:130 cadence:257
python3 "$D"/cadence_results.py cadenceCheck
