#!/bin/bash
# From the extracted research/experiments/v27 folder.
set -euo pipefail
export BINDIR=/tmp/ic27
unset LOG ROUTE_RNG ROUTE_TL DOSE
mkdir -p "$BINDIR" ../../../bin
python3 audit.py
python3 transfer.py
python3 check_regret.py
python3 joint_check.py
python3 pack.py
cmp compact.cpp ../../../versions/compact/v27.cpp
cmp release.cpp ../../sources/former_names/solver_v27.cpp
python3 packfast.py
cmp compact_b.cpp ../../../versions/compact/v27b.cpp
cmp release_b.cpp ../../sources/former_names/solver_v27b.cpp
g++ -O2 -std=c++17 ../../../scorer/local_scorer.cpp -o "$BINDIR/score"
python3 verify_orders.py orders
python3 checkfast.py ordersfast
python3 stats.py fast.csv standardfast.csv
python3 pairedfast.py fast.csv
python3 speedcheck.py
python3 jointstats.py
python3 stats.py confirm.csv standard.csv
python3 paired.py confirm.csv
python3 paired.py standard.csv
if [ "${1-}" = "run" ]; then
 bash setup.sh
 bash final.sh
 bash fast.sh
fi
