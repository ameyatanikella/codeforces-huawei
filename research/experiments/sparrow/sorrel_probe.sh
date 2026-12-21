set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
python3 "$D"/sorrel.py
bash "$D"/compile.sh sorrel
refs="kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min"
SEED=7195183 PANEL=1,2,3,5,7,9,11,13,15,17,19,21,23,24,25 python3 "$D"/bench.py sorrelCheck @"$B"/broad 0 .74 $refs sorrel:16384 sorrel:16385 sorrel:16387 sorrel:16401 sorrel:16431 sorrel:16449 sorrel:16515
python3 "$D"/sorrel_results.py sorrelCheck
