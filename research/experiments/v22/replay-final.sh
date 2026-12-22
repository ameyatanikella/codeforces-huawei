#!/usr/bin/env bash
# Run this from an extracted copy of the archive.
set -euo pipefail
cd "$(dirname "$0")"
root="$(cd ../../..;pwd)"
export WORKERS="${WORKERS:-2}"
export BINDIR="$(mktemp -d "${TMPDIR:-/tmp}/v22.XXXXXXXX")"
trap 'rm -rf -- "$BINDIR"' EXIT
unset ROUTE_TL ROUTE_RNG LOG
CXX="${CXX:-g++}"
python3 pack.py
cmp compact.cpp "$root/versions/compact/v22.cpp"
cmp candidate.cpp "$root/research/sources/former_names/solver_v22.cpp"
"$CXX" -O2 -std=c++17 "$root/scorer/local_scorer.cpp" -o "$BINDIR/score"
for arm in v20 v21 v22;do
 "$CXX" -O3 -march=native -std=c++20 "$root/versions/compact/$arm.cpp" -o "$BINDIR/$arm"
 for i in 1 2;do
  "$BINDIR/$arm" < "$root/research/tests/ex/ex$i.in" > "$BINDIR/s$i.out"
  "$BINDIR/score" "$root/research/tests/ex/ex$i.in" "$BINDIR/s$i.out"
 done
done
"$CXX" -O2 -std=c++20 verify.cpp -o "$BINDIR/check"
"$BINDIR/check"
python3 oracle.py
python3 miss.py
if [[ "${1:-}" == "smoke" ]];then exit;fi
python3 fresh.py
python3 bench.py replay-final.csv 2 v20,v21,v22 12345 "$BINDIR"/{proxy,other,shift}*/*.in
python3 audit.py replay-final.csv
python3 mkupper.py
"$CXX" -O3 -march=native -std=c++20 upper.cpp -o "$BINDIR/upper"
python3 upper.py replay-final.csv
if [[ "${1:-}" == "both" ]];then
 python3 dualpack.py
 "$CXX" -O3 -march=native -std=c++20 dualcompact.cpp -o "$BINDIR/dual"
 python3 second.py
 python3 bench.py replay-second.csv 2 v20,v21,v22,dual 12345 "$BINDIR"/second/{proxy,other,shift}*/*.in
 python3 report.py replay-second.csv
 python3 paired.py replay-second.csv
fi
