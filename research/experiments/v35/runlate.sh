#!/bin/bash
set -eu
bash run.sh late
python3 bench.py late1 1.95 dev1 late late:HEAT=1.45:ROUNDS=1 late:ROUNDS=4:HEAT=3.2:EARLY=.48 late:HEAT=1.05:ROUNDS=2:LOW=.72 late:TAIL=.94:ROUNDS=1:HEAT=2.0:LOW=.25
python3 stats.py late1.csv
python3 late_stats.py late1
