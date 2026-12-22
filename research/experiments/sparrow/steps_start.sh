set -eo pipefail
D=research/experiments/sparrow
python3 -u "$D"/steps117.py build
python3 -u "$D"/steps117.py test
