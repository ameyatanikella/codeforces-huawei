set -eu
bash build.sh current breadth
WORKERS=6 python3 bench.py motion0 1.58 probe0,trial0 stages current breadth
python3 measurecuts.py motion0
python3 stats.py motion0.csv
SHORT=1 python3 strata.py motion0 breadth
