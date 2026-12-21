set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
python3 "$D"/switchback.py
bash "$D"/compile.sh switchback
SEED=7269537 python3 "$D"/bench.py swingTest @"$B"/aspen 0 .73 kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min switchback:0 switchback:1 switchback:2 switchback:3
python3 "$D"/switchback_results.py swingTest
