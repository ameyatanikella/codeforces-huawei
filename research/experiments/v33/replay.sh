#!/bin/bash
set -euo pipefail
unset LOG ROUTE_TL ROUTE_RNG DOSE
export BINDIR="${BINDIR:-$(mktemp -d /tmp/replay33.XXXXXXXX)}"
mkdir -p "$BINDIR" ../../../bin
cmp base.cpp ../../sources/former_names/solver_v27b.cpp
for t in '' B C; do
 python3 "pack$t.py"
 v=v33$(echo "$t" | tr A-Z a-z)
 cmp "compact$t.cpp" "../../../versions/compact/$v.cpp"
 cmp "release$t.cpp" "../../sources/former_names/solver_$v.cpp"
done
g++ -O2 -std=c++17 ../../../scorer/local_scorer.cpp -o "$BINDIR/score"
for t in '' B C; do python3 "check$t.py" "orders$t";done
python3 - <<'PY'
import fresh
for job in fresh.jobs():
 if job[0] in ('proxy4','proxy5'):fresh.make(job)
PY
python3 verify_external.py external
python3 affine.py ordersC
SAVED=ordersC python3 ceiling.py
python3 test_ceiling.py
ORDERS=. python3 cost_audit.py a B C
python3 aggregate.py
python3 evaluate.py confirm.csv confirmB.csv
python3 view.py
if [ "${1:-}" = run ]; then
 export BINDIR=/tmp/ic33
 bash setup.sh
 bash confirm.sh
 bash runfull.sh
 bash fullB.sh
 bash confirmB.sh
 bash fullC.sh
 bash external.sh
 python3 aggregate.py
fi
