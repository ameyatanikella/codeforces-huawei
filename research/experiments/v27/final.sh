#!/bin/bash
set -euo pipefail
export BINDIR=/tmp/ic27
unset LOG ROUTE_TL ROUTE_RNG DOSE
bash validation.sh
cp compact.cpp ../../../versions/compact/v27.cpp
cp release.cpp ../../sources/former_names/solver_v27.cpp
cp /tmp/ic27/v27 ../../../bin/v27
cmp ../../../versions/compact/v20.cpp ../../../v20.cpp
diff -u ../v26/release_b.cpp release.cpp > v27.diff || test $? -eq 1
wc -lc ../../../versions/compact/v27.cpp
python3 fresh.py
python3 shift.py 27 8
python3 axes.py 27277 6
date
python3 bench.py confirm.csv 2 v20,v26b,v27 12345 /tmp/ic27/proxy[0-3]/*.in /tmp/ic27/world27/*/*.in /tmp/ic27/axes27277/*/*.in
python3 stats.py confirm.csv | tee confirm.log
date
python3 default_time.py
cp standard_restart.csv standard.csv
python3 verify_orders.py | tee verify_orders.log
python3 paired.py confirm.csv |tee paired.log
python3 paired.py standard.csv |tee paired_default.log
python3 stats.py standard.csv | tee standard.log
for v in v20 v26b v27; do
 python3 measure.py "$v" ../../tests/tests/cost_500.in
done
/usr/bin/time -l /tmp/ic27/v27 <../../tests/tests/cost_500.in > /tmp/ic27/time.out || true
/tmp/ic27/score ../../tests/tests/cost_500.in /tmp/ic27/time.out
date
