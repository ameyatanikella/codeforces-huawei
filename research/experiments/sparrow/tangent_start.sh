set -e
D=research/experiments/sparrow
python3 "$D"/tangent.py
bash "$D"/compile.sh tangent
python3 -u "$D"/tangent_pilot.py
