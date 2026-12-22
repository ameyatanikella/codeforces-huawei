set -eo pipefail
D=research/experiments/sparrow
bash "$D"/compile.sh pocket
python3 -u "$D"/pocket_test.py
