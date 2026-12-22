#!/usr/bin/env bash
# Use an extracted copy. Use all to regenerate the 170 cases and rerun both comparisons.
set -euo pipefail
cd "$(dirname "$0")"
root="$(cd ../../..;pwd)"
export WORKERS="${WORKERS:-2}"
export BINDIR="$(mktemp -d "${TMPDIR:-/tmp}/v25.XXXXXXXX")"
trap 'rm -rf -- "$BINDIR"' EXIT
unset ROUTE_TL ROUTE_RNG LOG DOSE
CXX="${CXX:-g++}"
python3 pack.py
python3 trace.py
cmp compact.cpp "$root/versions/compact/v25.cpp"
cmp release.cpp "$root/research/sources/former_names/solver_v25.cpp"
"$CXX" -O2 -std=c++17 "$root/scorer/local_scorer.cpp" -o "$BINDIR/score"
"$CXX" -std=c++20 -O3 -march=native "$root/versions/compact/v24.cpp" -o "$BINDIR/legacy24"
for arm in v20 v24 v25;do
 "$CXX" -O3 -march=native -std=c++23 "$root/versions/compact/$arm.cpp" -o "$BINDIR/$arm"
 for i in 1 2;do
  "$BINDIR/$arm" < "$root/research/tests/ex/ex$i.in" > "$BINDIR/s$i.out"
  "$BINDIR/score" "$root/research/tests/ex/ex$i.in" "$BINDIR/s$i.out"
 done
done
"$CXX" -O2 -std=c++23 verify.cpp -o "$BINDIR/check"
"$BINDIR/check"
python3 oracle.py
python3 audit.py
python3 transfer.py
python3 component.py
python3 stats.py confirm.csv standard.csv
python3 verify_orders.py orders
python3 lang.py orders
python3 comparison.py orders
python3 paired.py confirm.csv
if [[ "${1:-smoke}" == "all" ]]; then
 python3 fresh.py
 python3 shift.py 25 8
 python3 axes.py 25255 6
 python3 bench.py replay.csv 2 v20,v24,v25 12345 "$BINDIR"/proxy*/*.in "$BINDIR"/world25/*/*.in "$BINDIR"/axes25255/*/*.in
 python3 stats.py replay.csv
 python3 default_time.py
 python3 stats.py standard_restart.csv
fi
