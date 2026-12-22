set -eo pipefail
D=research/experiments/sparrow
python3 "$D"/pair_stability.py external_work_test > "$D"/external_work_stability.txt
cat "$D"/external_work_stability.txt
