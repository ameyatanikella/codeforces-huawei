set -eo pipefail
D=research/experiments/sparrow
bash "$D"/compile.sh inlay
python3 -u "$D"/inlay_test.py
