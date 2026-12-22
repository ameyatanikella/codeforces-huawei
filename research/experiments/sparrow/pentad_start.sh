set -eo pipefail
D=research/experiments/sparrow
bash "$D"/compile.sh pentad
python3 -u "$D"/pentad_test.py
