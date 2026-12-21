#!/bin/bash
set -euo pipefail
export BINDIR=${BINDIR:-/tmp/ic23}
python3 validate_transfer.py |tee generalization.log
bash testextra.sh
g++ -O3 -march=native -Wall -std=c++20 lab.cpp -o "$BINDIR/lab"
python3 axes.py 11958 6
python3 bench.py controls.csv 2 'v20,v22,v23,lab,lab:GR=256:GT=1.18:LIMIT=4:GROW=6,lab:GR=1000000000' 12345 "$BINDIR"/axes11958/*/*.in
python3 report.py controls.csv
