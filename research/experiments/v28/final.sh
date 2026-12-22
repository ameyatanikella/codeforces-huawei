#!/bin/bash
set -euo pipefail
export BINDIR=/tmp/ic28
unset LOG ROUTE_TL ROUTE_RNG DOSE
bash validation.sh
cp compact.cpp ../../../versions/compact/v28.cpp
cp release.cpp ../../sources/former_names/solver_v28.cpp
cp /tmp/ic28/v28 ../../../bin/v28
cmp ../../../versions/compact/v20.cpp ../../../v20.cpp
diff -u ../v27/release_b.cpp release.cpp > v28.diff || test $? -eq 1
wc -lc ../../../versions/compact/v28.cpp
python3 fresh.py
python3 shift.py 28 8
python3 axes.py 28288 6
date
python3 bench.py confirm.csv 2 v20,v27b,v28,holes 12345 /tmp/ic28/proxy[0-3]/*.in /tmp/ic28/world28/*/*.in /tmp/ic28/axes28288/*/*.in
python3 split.py
python3 stats.py primary.csv | tee confirm.log
date
python3 default_time.py
cp standard_restart.csv standard.csv
python3 verify_orders.py | tee verify_orders.log
python3 paired.py primary.csv |tee paired.log
python3 paired.py standard.csv |tee paired_default.log
python3 stats.py standard.csv | tee standard.log
for v in v20 v27b v28; do
 python3 measure.py "$v" ../../tests/tests/cost_500.in
done
/usr/bin/time -l /tmp/ic28/v28 <../../tests/tests/cost_500.in > /tmp/ic28/time.out || true
/tmp/ic28/score ../../tests/tests/cost_500.in /tmp/ic28/time.out
date
