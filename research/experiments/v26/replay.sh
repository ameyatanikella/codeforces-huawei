#!/usr/bin/env bash
# Use an extracted copy. Use all to regenerate the 170 cases and rerun both comparisons.
set -euo pipefail
cd "$(dirname "$0")"
root="$(cd ../../..;pwd)"
export WORKERS="${WORKERS:-2}"
export BINDIR="$(mktemp -d "${TMPDIR:-/tmp}/v26.XXXXXXXX")"
trap 'rm -rf -- "$BINDIR"' EXIT
unset ROUTE_TL ROUTE_RNG LOG DOSE
CXX="${CXX:-g++}"
python3 pack.py
python3 pack_b.py
cmp compact_b.cpp "$root/versions/compact/v26b.cpp"
cmp release_b.cpp "$root/research/sources/former_names/solver_v26b.cpp"
python3 trace.py
cmp compact.cpp "$root/versions/compact/v26.cpp"
cmp release.cpp "$root/research/sources/former_names/solver_v26.cpp"
"$CXX" -O2 -std=c++17 "$root/scorer/local_scorer.cpp" -o "$BINDIR/score"
for arm in v20 v25 v26 v26b;do
 "$CXX" -O3 -march=native -std=c++20 "$root/versions/compact/$arm.cpp" -o "$BINDIR/$arm"
 for i in 1 2;do
  "$BINDIR/$arm" < "$root/research/tests/ex/ex$i.in" > "$BINDIR/s$i.out"
  "$BINDIR/score" "$root/research/tests/ex/ex$i.in" "$BINDIR/s$i.out"
 done
done
"$CXX" -O2 -std=c++20 verify.cpp -o "$BINDIR/check"
"$BINDIR/check"
python3 two.py
python3 census.py
"$CXX" -std=c++20 -O3 checkcuts.cpp -o "$BINDIR/cuts"
"$CXX" -std=c++20 -O3 checktwo.cpp -o "$BINDIR/double"
python3 oracle.py
python3 oracle_b.py
python3 sumcuts.py
python3 witness.py prior
python3 calctransfer.py
python3 mirror_make.py
python3 mirror_gen.py 26619 5
python3 mirror_audit.py mapped
python3 split.py
python3 followup.py
python3 audit.py
python3 stats.py confirm.csv standard.csv
python3 verify_orders.py orders
python3 verify_b.py orders_b
python3 paired_b.py standard_b.csv
python3 paired.py confirm.csv
if [[ "${1:-smoke}" == "all" ]]; then
 cp census.csv "$BINDIR/a"
 cp paired_census.csv "$BINDIR/b"
 bash census.sh prior
 bash two.sh prior
 cmp census.csv "$BINDIR/a" && cmp paired_census.csv "$BINDIR/b"
 python3 fresh.py
 python3 shift.py 26 8
 python3 axes.py 26266 6
 python3 bench.py replay.csv 2 v20,v25,v26 12345 "$BINDIR"/proxy[0-3]/*.in "$BINDIR"/world26/*/*.in "$BINDIR"/axes26266/*/*.in
 python3 stats.py replay.csv
 python3 default_time.py
 python3 stats.py standard_restart.csv
 bash mirror.sh
 bash split.sh
 bash followup.sh
 python3 default_b.py
 python3 verify_b.py
fi
