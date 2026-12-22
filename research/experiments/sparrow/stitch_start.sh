set -eo pipefail
D=research/experiments/sparrow
bash "$D"/compile.sh stitch
python3 -u "$D"/stitch_test.py
