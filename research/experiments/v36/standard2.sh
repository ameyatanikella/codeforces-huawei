set -eu
WORKERS=4 python3 bench.py standard2 full shh vstar vreef vrow vemit vcurr
python3 stats.py standard2.csv
python3 families.py standard2
