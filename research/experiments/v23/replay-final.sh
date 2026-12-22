#!/usr/bin/env bash
# Use an extracted copy. Full mode regenerates the 170-case blind comparison.
set -euo pipefail
cd "$(dirname "$0")"
root="$(cd ../../..;pwd)"
export WORKERS="${WORKERS:-2}"
export BINDIR="$(mktemp -d "${TMPDIR:-/tmp}/v23.XXXXXXXX")"
trap 'rm -rf -- "$BINDIR"' EXIT
unset ROUTE_TL ROUTE_RNG LOG DOSE
CXX="${CXX:-g++}"
python3 freeze.py
cmp ready.cpp "$root/versions/compact/v23.cpp"
cmp release.cpp "$root/research/sources/former_names/solver_v23.cpp"
"$CXX" -O2 -std=c++17 "$root/scorer/local_scorer.cpp" -o "$BINDIR/score"
for arm in v20 v22 v23;do
 "$CXX" -O3 -march=native -std=c++20 "$root/versions/compact/$arm.cpp" -o "$BINDIR/$arm"
 for i in 1 2;do
  "$BINDIR/$arm" < "$root/research/tests/ex/ex$i.in" > "$BINDIR/s$i.out"
  "$BINDIR/score" "$root/research/tests/ex/ex$i.in" "$BINDIR/s$i.out"
 done
done
"$CXX" -O2 -std=c++20 verify_final.cpp -o "$BINDIR/check"
"$BINDIR/check"
python3 oracle.py
python3 audit.py
python3 transfer.py
python3 validate_transfer.py
python3 component.py
python3 stats.py confirm.csv standard.csv
if [[ "${1:-}" == "smoke" ]];then exit;fi
"$CXX" -O3 -march=native -std=c++20 compact.cpp -o "$BINDIR/proto"
python3 new_seeds.py
python3 shift.py 3 8
python3 axes.py 79382 6
python3 bench.py replay-final.csv 2 v20,v22,v23,proto 12345 "$BINDIR"/proxy[4567]/*.in "$BINDIR"/world3/*/*.in "$BINDIR"/axes79382/*/*.in
python3 stats.py replay-final.csv
if [[ "${1:-}" = "all" ]]; then
 # Restore v23 here to mean the early prototype used in the diagnostic runs.
 cp "$BINDIR/proto" "$BINDIR/v23"
 cp gibbs.inc "$BINDIR/current.inc"
 cp preliminary_gibbs.inc gibbs.inc
 bash broad.sh
 cp "$BINDIR/current.inc" gibbs.inc
 python3 validate_transfer.py
fi
