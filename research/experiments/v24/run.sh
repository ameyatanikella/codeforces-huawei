#!/bin/bash
set -euo pipefail
export BINDIR=/tmp/ic24
python3 build"$1".py
g++ -O3 -march=native -std=c++20 -Wall lab.cpp -o "$BINDIR/lab"
for a in v20 v23 lab;do "$BINDIR/$a" <../../tests/ex/ex1.in >"$BINDIR/check";done
LOG=1 python3 bench.py "s$1.csv" "${3:-1.35}" "v20,v23,$2" 12345 $(python3 cases.py "${4:-1}")
python3 report.py "s$1.csv" |cut -c1-90
