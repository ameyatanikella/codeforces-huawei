set -eu
bash build.sh rapid0 rapid1 rapid2 rapid3 rapid4 rapid5 rapid6 rapid7
WORKERS=6 python3 bench.py faster1 1.36 trial0,study1 stages rapid0 rapid1 rapid2 rapid3 rapid4 rapid5 rapid6 rapid7
python3 totals.py faster1
python3 stats.py faster1.csv
