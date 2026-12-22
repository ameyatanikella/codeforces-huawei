set -eo pipefail
D=research/experiments/sparrow
bash "$D"/compile.sh undertow
python3 -u "$D"/undertow_test.py
