set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
python3 "$D"/lapidary.py
bash "$D"/compile.sh lapidary
arms='kagu_min kagu_min:r v38_original v38_original:r v36d spinnaker roller_min lapidary'
SEED=4971954 python3 "$D"/bench.py lapidaryM @"$B"/bandMedium2 012 .67 $arms
SEED=7741905 python3 "$D"/bench.py lapidaryA @"$B"/alpine 1 1.89 $arms
SEED=7938827 python3 "$D"/bench.py lapidaryW @"$B"/willow 1 1.89 $arms
python3 "$D"/lapidary_results.py lapidaryM lapidaryA lapidaryW|tee "$D"/lapidary125.txt
