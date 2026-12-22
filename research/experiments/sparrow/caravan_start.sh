set -eo pipefail
D=research/experiments/sparrow
bash "$D"/compile.sh caravan
python3 -u "$D"/caravan_test.py
