set -euo pipefail
export BINDIR=/tmp/ic28
unset LOG ROUTE_RNG ROUTE_TL DOSE
bash validation_b.sh
cp compact_b.cpp ../../../versions/compact/v28b.cpp
cp release_b.cpp ../../sources/former_names/solver_v28b.cpp
cp /tmp/ic28/v28b ../../../bin/v28b
diff -u release.cpp release_b.cpp >v28b.diff || test $? -eq 1
python3 fresh_b.py
python3 shift.py 286 4
date
python3 bench.py confirm_b.csv 1.9 v20,v27b,v28,v28b 12345 /tmp/ic28/proxyB[01]/*.in /tmp/ic28/world286/*/*.in
python3 stats.py confirm_b.csv |tee stats_b.log
python3 paired_b.py confirm_b.csv |tee paired_b.log
date
python3 default_b.py
python3 verify_b.py |tee default_b.log
python3 paired_b.py standard_b.csv |tee terms_b.log
date
