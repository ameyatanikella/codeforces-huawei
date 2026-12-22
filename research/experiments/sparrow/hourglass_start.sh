set -eo pipefail
D=research/experiments/sparrow
python3 "$D"/hourglass.py
bash "$D"/compile.sh hourglass
python3 -u "$D"/hourglass_test.py
