set -e
D=research/experiments/sparrow
python3 -u "$D"/sunpath_check.py build
python3 -u "$D"/sunpath_check.py test
