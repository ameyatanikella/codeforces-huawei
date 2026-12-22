#!/usr/bin/env bash
# Use an extracted copy. Use all to regenerate the 170 cases and rerun both comparisons.
set -euo pipefail
cd "$(dirname "$0")"
root="$(cd ../../..;pwd)"
export WORKERS="${WORKERS:-2}"
export BINDIR="$(mktemp -d "${TMPDIR:-/tmp}/v24.XXXXXXXX")"
trap 'rm -rf -- "$BINDIR"' EXIT
unset ROUTE_TL ROUTE_RNG LOG DOSE
CXX="${CXX:-g++}"
python3 pack.py
cmp compact.cpp "$root/versions/compact/v24.cpp"
cmp release.cpp "$root/research/sources/former_names/solver_v24.cpp"
"$CXX" -O2 -std=c++17 "$root/scorer/local_scorer.cpp" -o "$BINDIR/score"
for arm in v20 v23 v24;do
 "$CXX" -O3 -march=native -std=c++20 "$root/versions/compact/$arm.cpp" -o "$BINDIR/$arm"
 for i in 1 2;do
  "$BINDIR/$arm" < "$root/research/tests/ex/ex$i.in" > "$BINDIR/s$i.out"
  "$BINDIR/score" "$root/research/tests/ex/ex$i.in" "$BINDIR/s$i.out"
 done
done
"$CXX" -O2 -std=c++20 verify.cpp -o "$BINDIR/check"
"$BINDIR/check"
python3 oracle.py
python3 audit.py
python3 transfer.py
python3 component.py
python3 stats.py confirm.csv standard.csv
python3 verify_orders.py orders
python3 paired.py confirm.csv
if [[ "${1:-smoke}" == "all" ]]; then
 python3 fresh.py
 python3 shift.py 24 8
 python3 axes.py 24244 6
 python3 bench.py replay.csv 2 v20,v23,v24 12345 "$BINDIR"/proxy*/*.in "$BINDIR"/world24/*/*.in "$BINDIR"/axes24244/*/*.in
 python3 stats.py replay.csv
 python3 default_time.py
 python3 stats.py standard_restart.csv
fi
