#!/bin/bash
# Run inside an extracted research/experiments/v28 directory.
set -euo pipefail
export BINDIR=/tmp/ic28
unset LOG ROUTE_RNG ROUTE_TL DOSE
mkdir -p "$BINDIR" ../../../bin
python3 audit.py
python3 transfer.py
python3 pack.py
cmp compact.cpp ../../../versions/compact/v28.cpp
cmp release.cpp ../../sources/former_names/solver_v28.cpp
python3 pack_h.py
python3 pack_b.py
cmp compact_h.cpp compact_b.cpp
cmp compact_b.cpp ../../../versions/compact/v28b.cpp
cmp release_b.cpp ../../sources/former_names/solver_v28b.cpp
python3 pack_c.py
cmp compact_c.cpp ../../../versions/compact/v28c.cpp
cmp release_c.cpp ../../sources/former_names/solver_v28c.cpp
python3 pack_d.py
cmp compact_d.cpp ../../../versions/compact/v28d.cpp
cmp release_d.cpp ../../sources/former_names/solver_v28d.cpp
python3 pack_merger.py
g++ -O2 -std=c++17 ../../../scorer/local_scorer.cpp -o "$BINDIR/score"
python3 verify_orders.py orders
python3 verify_b.py orders_b
python3 verify_c.py orders_c
python3 verify_d.py orders_d
python3 compare.py
python3 pool.py
python3 stats.py primary.csv confirm_b.csv
python3 paired_b.py confirm_b.csv
python3 counts.py scale repeat saved
python3 fresh_final.py
python3 verify_final.py orders_final
python3 combination.py
python3 verify_dheld.py held_d
python3 combined_d.py
python3 analyze_full.py
python3 check_saved.py
if [ "${1-}" = "run" ]; then
 bash setup.sh
 bash final.sh
 bash run_b.sh
 bash final_c.sh
 bash holdout.sh
 bash test_d.sh
 python3 crossbench.py
 python3 pool.py
 python3 scale.py
 python3 repeats.py
 python3 mechanism.py
 python3 counts.py scale repeat
fi
