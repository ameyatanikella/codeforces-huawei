set -e
D=research/experiments/sparrow
python3 "$D"/parallax.py
bash "$D"/compile.sh parallax
python3 -u "$D"/parallax_pilot.py
