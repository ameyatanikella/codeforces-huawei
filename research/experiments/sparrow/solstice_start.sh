set -eo pipefail
D=research/experiments/sparrow
python3 -u "$D"/foreshore.py build
python3 -u "$D"/solstice.py prep test
