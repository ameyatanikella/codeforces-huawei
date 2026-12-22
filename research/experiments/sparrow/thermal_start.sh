set -eo pipefail
D=research/experiments/sparrow
bash "$D"/compile.sh thermal
python3 -u "$D"/thermal_test.py
