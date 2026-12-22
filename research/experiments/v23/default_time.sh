#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
export BINDIR="${BINDIR:-/tmp/ic23}/default_verify"
mkdir -p "$BINDIR"
unset ROUTE_TL ROUTE_RNG LOG DOSE
cmp ../../../versions/compact/v23.cpp ready.cpp
cmp ../../../versions/compact/v20.cpp ../../../v20.cpp
g++ -O2 -std=c++17 ../../../scorer/local_scorer.cpp -o "$BINDIR/score"
for a in v20 v22 v23; do
 g++ -O3 -march=native -std=c++20 -Wall ../../../versions/compact/"$a".cpp -o "$BINDIR/$a"
 "$BINDIR/$a" <../../tests/ex/ex1.in >"$BINDIR/sample.out"
 "$BINDIR/score" ../../tests/ex/ex1.in "$BINDIR/sample.out" | grep 'valid: yes'
done
python3 default_time.py
python3 stats.py standard_restart.csv
if [[ ! -e standard_interrupted.csv ]]; then cp standard.csv standard_interrupted.csv;fi
cp standard_restart.csv standard.csv
for a in v20 v23;do
 python3 measure.py "$a" ../../tests/tests/cost_500.in
done |tee maxrss.log
for a in v20 v23; do
 echo "$a"
 /usr/bin/time -l "$BINDIR/$a" < ../../tests/tests/cost_500.in >"$BINDIR/$a-time.out" || true
 "$BINDIR/score" ../../tests/tests/cost_500.in "$BINDIR/$a-time.out"
done >time.log 2>&1
cat time.log
