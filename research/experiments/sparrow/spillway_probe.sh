set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
python3 "$D"/spillway.py
bash "$D"/compile.sh spillway
base='kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min spoonbill_min'
SEED=2845304 PANEL=1,2,3,5,6,7,9,10,11,14,17,18,20,22,23,24,25 python3 "$D"/bench.py spillCheck @"$B"/broad 0 1.03 $base spillway:8192 spillway:8193 spillway:8197 spillway:8201 spillway:8203 spillway:8207 spillway:8223 spillway:8239 spillway:8335 spillway:9231 spillway:10255
python3 "$D"/spillway_results.py spillCheck
