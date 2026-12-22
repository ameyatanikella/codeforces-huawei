set -eo pipefail
D=research/experiments/sparrow
bash "$D"/compile.sh riprap
python3 -u "$D"/riprap_test.py
