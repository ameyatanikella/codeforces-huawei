#!/bin/bash
set -euo pipefail
export BINDIR=/tmp/ic25
unset LOG ROUTE_TL ROUTE_RNG DOSE
bash validation.sh
cp compact.cpp ../../../versions/compact/v25.cpp
cp release.cpp ../../sources/former_names/solver_v25.cpp
cp /tmp/ic25/v25 ../../../bin/v25
cmp ../../../versions/compact/v20.cpp ../../../v20.cpp
diff -u ../v24/release.cpp release.cpp > v25.diff || test $? -eq 1
wc -lc ../../../versions/compact/v25.cpp
python3 fresh.py
python3 shift.py 25 8
python3 axes.py 25255 6
date
python3 bench.py confirm.csv 2 v20,v24,v25 12345 /tmp/ic25/proxy*/*.in /tmp/ic25/world25/*/*.in /tmp/ic25/axes25255/*/*.in
python3 stats.py confirm.csv | tee confirm.log
date
python3 default_time.py
cp standard_restart.csv standard.csv
python3 lang.py |tee lang.log
python3 verify_orders.py | tee verify_orders.log
python3 paired.py confirm.csv |tee paired.log
python3 paired.py standard.csv |tee paired_default.log
python3 stats.py standard.csv | tee standard.log
for v in v20 v24 v25; do
 python3 measure.py "$v" ../../tests/tests/cost_500.in
done
/usr/bin/time -l /tmp/ic25/v25 <../../tests/tests/cost_500.in > /tmp/ic25/time.out || true
/tmp/ic25/score ../../tests/tests/cost_500.in /tmp/ic25/time.out
date
