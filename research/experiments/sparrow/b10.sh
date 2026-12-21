set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
bash "$D"/compile.sh swift swift_min ribbon
python3 "$D"/check.py swift
arms='spinnaker spinnaker:r v36d v38_original v38_original:r rook_min swift_min ribbon:3 ribbon:19 ribbon:327683 ribbon:335891 ribbon:327699 ribbon:327696'
SEED=2957423 python3 "$D"/bench.py ribbonB @"$B"/broad 12 1.65 $arms
SEED=2957423 python3 "$D"/bench.py ribbonX @"$B"/mixed 01 1.65 $arms
SEED=2957423 python3 "$D"/bench.py ribbonO crestR3_100 23 1.65 $arms
