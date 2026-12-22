set -e
D=research/experiments/sparrow
python3 "$D"/reprise.py
bash "$D"/compile.sh reprise
python3 -u "$D"/reprise_pilot.py
