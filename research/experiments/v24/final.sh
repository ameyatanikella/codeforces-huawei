#!/bin/bash
set -euo pipefail
export BINDIR=/tmp/ic24
unset LOG ROUTE_TL ROUTE_RNG DOSE
bash validation.sh
cp compact.cpp ../../../versions/compact/v24.cpp
cp release.cpp ../../sources/former_names/solver_v24.cpp
cp /tmp/ic24/v24 ../../../bin/v24
cmp ../../../versions/compact/v20.cpp ../../../v20.cpp
diff -u ../v23/release.cpp release.cpp > v24.diff || test $? -eq 1
wc -lc ../../../versions/compact/v24.cpp
python3 fresh.py
python3 shift.py 24 8
python3 axes.py 24244 6
date
python3 bench.py confirm.csv 2 v20,v23,v24 12345 /tmp/ic24/proxy*/*.in /tmp/ic24/world24/*/*.in /tmp/ic24/axes24244/*/*.in
python3 stats.py confirm.csv | tee confirm.log
date
python3 default_time.py
cp standard_restart.csv standard.csv
cp standard.csv ../../results/scorecards/v24_default_time.csv
python3 stats.py standard.csv | tee standard.log
for v in v20 v23 v24; do
 python3 measure.py "$v" ../../tests/tests/cost_500.in
done
/usr/bin/time -l /tmp/ic24/v24 <../../tests/tests/cost_500.in > /tmp/ic24/time.out || true
/tmp/ic24/score ../../tests/tests/cost_500.in /tmp/ic24/time.out
date
