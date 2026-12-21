set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
python3 "$D"/brass.py
bash "$D"/compile.sh brass
refs="kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min"
SEED=8354171 PANEL=1,2,4,5,6,9,11,14,16,17,19,20,22,23,25 python3 "$D"/bench.py brassCheck @"$B"/broad 1 .73 $refs brass:16384 brass:16385 brass:16387 brass:16389 brass:16393 brass:16401 brass:16417 brass:24576
python3 "$D"/brass_results.py brassCheck
