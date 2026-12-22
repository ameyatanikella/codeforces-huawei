set -e
D=research/experiments/sparrow
python3 "$D"/sector.py
bash "$D"/compile.sh sector
python3 -u "$D"/sector_pilot.py
