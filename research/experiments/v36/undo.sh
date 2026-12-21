set -e
bash build.sh unwind
WORKERS=7 python3 bench.py undo1 1.5 study2,study3 stages twins0 unwind unwind:PERIOD=8192:FALL=.15:FREQ=1.65:COUNT=1 unwind:PERIOD=2048:LAYERS=3:FREQ=1.2:FALL=.58 unwind:PERIOD=16384:FALL=.3:FREQ=2.5:COOLED=.09 unwind:PERIOD=4096:FALL=.6:FREQ=1:COOLED=.03 unwind:PERIOD=2048:LAYERS=2:FREQ=2.1:FALL=.1:COOLED=.064
python3 stats.py undo1.csv
python3 totals.py undo1
