set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
python3 "$D"/viaduct.py
bash "$D"/compile.sh viaduct
base='kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min spoonbill_min'
SEED=5877153 PANEL=1,2,3,5,6,7,9,10,11,14,17,18,20,22,23,24,25 python3 "$D"/bench.py viaductCheck @"$B"/broad 1 .95 $base viaduct:8192 viaduct:8193 viaduct:8194 viaduct:8195 viaduct:8197 viaduct:8199 viaduct:8201 viaduct:8203 viaduct:8210 viaduct:8211 viaduct:8227
python3 "$D"/viaduct_results.py viaductCheck
