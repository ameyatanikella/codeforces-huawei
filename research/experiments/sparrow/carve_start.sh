set -eo pipefail
D=research/experiments/sparrow
python3 "$D"/carve.py
bash "$D"/compile.sh carve
python3 -u "$D"/carve_test.py
