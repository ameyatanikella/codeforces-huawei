set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
python3 "$D"/cove.py
bash "$D"/compile.sh cove
refs="kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min"
SEED=7152871 python3 "$D"/bench.py coveCheck @"$B"/willow 2 .64 $refs cove:24576 cove:16384 cove:16385 cove:16448 cove:16449 cove:17504 cove:16896 cove:16456 cove:16416 cove:16512 cove:16480
python3 "$D"/cove_results.py coveCheck
