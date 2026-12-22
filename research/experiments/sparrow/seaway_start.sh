set -eo pipefail
D=research/experiments/sparrow
python3 -u "$D"/seaway.py build
python3 -u "$D"/seaway_test.py
