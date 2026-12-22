set -e
D=research/experiments/sparrow
python3 "$D"/bearing.py
bash "$D"/compile.sh bearing
python3 -u "$D"/bearing_pilot.py
