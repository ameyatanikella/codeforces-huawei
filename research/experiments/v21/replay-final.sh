#!/usr/bin/env bash
# From a copy of the evidence bundle, or the original project tree.
set -euo pipefail
cd "$(dirname "$0")"
root="$(cd ../../..;pwd)"
export WORKERS="${WORKERS:-2}"
export BINDIR="$(mktemp -d "${TMPDIR:-/tmp}/v21.XXXXXXXX")"
trap 'rm -rf -- "$BINDIR"' EXIT
unset ROUTE_RNG ROUTE_TL
CXX="${CXX:-g++}"
"$CXX" -O2 -std=c++17 "$root/scorer/local_scorer.cpp" -o "$BINDIR/score"
for arm in v20 v21; do
 "$CXX" -O3 -march=native -std=c++20 "$root/versions/compact/$arm.cpp" -o "$BINDIR/$arm"
 for i in 1 2; do
  "$BINDIR/$arm" < "$root/research/tests/ex/ex$i.in" > "$BINDIR/s$i.out"
  "$BINDIR/score" "$root/research/tests/ex/ex$i.in" "$BINDIR/s$i.out"
 done
done
python3 shrink.py "$root/research/sources/former_names/solver_v21.cpp" "$BINDIR/packed.cpp"
cmp "$BINDIR/packed.cpp" "$root/versions/compact/v21.cpp"
python3 free_bound.py
"$CXX" -O2 -std=c++20 verify.cpp -o "$BINDIR/check"
"$BINDIR/check"
if [[ "${1:-}" == "smoke" ]]; then exit; fi
python3 mkblind.py
python3 bench.py replay-final.csv 2 v20,v21 12345 "$BINDIR"/hold[5678]/*.in
python3 report.py replay-final.csv
python3 audit.py replay-final.csv rerun
