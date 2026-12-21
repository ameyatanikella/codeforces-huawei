set -eu
WORKERS=4 python3 bench.py standard1 full shh vnext vsim vsky vstar vwave >standard1.log 2>&1
python3 stats.py standard1.csv
