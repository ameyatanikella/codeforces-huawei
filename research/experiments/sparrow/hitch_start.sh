set -eo pipefail
D=research/experiments/sparrow
bash "$D"/compile.sh hitch
python3 -u "$D"/hitch_test.py
