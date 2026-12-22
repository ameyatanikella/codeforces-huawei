set -eo pipefail
D=research/experiments/sparrow
bash "$D"/compile.sh leeway
python3 "$D"/leeway_pilot.py
