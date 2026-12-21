#!/bin/bash
set -euo pipefail
export BINDIR=/tmp/ic22
unset ROUTE_TL ROUTE_RNG LOG
bash validation.sh 2>&1 |tee verification.log
shasum -a 256 compact.cpp candidate.cpp >freeze.txt
python3 fresh.py
python3 bench.py final.csv 2 v20,v21,v22 12345 "$BINDIR"/{proxy,other,shift}*/*.in
python3 report.py final.csv
python3 quality.py final.csv
python3 bench.py full.csv full v20,v21,v22 12345 ../research_v20/bench_shadow_holdout/*.in
python3 report.py full.csv
for a in v20 v21 v22;do
 /usr/bin/time -l "$BINDIR/$a" <../../tests/tests/cost_500.in >"$BINDIR/m$a.out" 2>"time-$a.log" || true
 python3 measure.py "$a" ../../tests/tests/cost_500.in
done |tee rss.log
