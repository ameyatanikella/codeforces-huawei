#!/bin/bash
set -euo pipefail
export BINDIR=/tmp/ic26
unset LOG ROUTE_TL ROUTE_RNG DOSE
bash validation.sh
cp compact.cpp ../../../versions/compact/v26.cpp
cp release.cpp ../../sources/former_names/solver_v26.cpp
cp /tmp/ic26/v26 ../../../bin/v26
cmp ../../../versions/compact/v20.cpp ../../../v20.cpp
diff -u ../v25/release.cpp release.cpp > v26.diff || test $? -eq 1
wc -lc ../../../versions/compact/v26.cpp
python3 fresh.py
python3 shift.py 26 8
python3 axes.py 26266 6
date
python3 bench.py confirm.csv 2 v20,v25,v26 12345 /tmp/ic26/proxy[0-3]/*.in /tmp/ic26/world26/*/*.in /tmp/ic26/axes26266/*/*.in
python3 stats.py confirm.csv | tee confirm.log
date
python3 default_time.py
cp standard_restart.csv standard.csv
python3 verify_orders.py | tee verify_orders.log
python3 paired.py confirm.csv |tee paired.log
python3 paired.py standard.csv |tee paired_default.log
python3 stats.py standard.csv | tee standard.log
for v in v20 v25 v26; do
 python3 measure.py "$v" ../../tests/tests/cost_500.in
done
/usr/bin/time -l /tmp/ic26/v26 <../../tests/tests/cost_500.in > /tmp/ic26/time.out || true
/tmp/ic26/score ../../tests/tests/cost_500.in /tmp/ic26/time.out
date
