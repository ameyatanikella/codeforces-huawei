set -eo pipefail
D=research/experiments/sparrow
bash "$D"/compile.sh saddle
python3 "$D"/saddle_pilot.py
