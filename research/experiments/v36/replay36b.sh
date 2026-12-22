#!/bin/bash
# Run after unpacking the evidence. No network activity and no submission.
set -euo pipefail
cd "$(dirname "$0")"
unset ROUTE_TL ROUTE_RNG
export D="$(mktemp -d "${TMPDIR:-/tmp}/replay36b.XXXXXXXX")"
export S=../../sources/former_names/solver_v27b.cpp
export WORKERS=${WORKERS:-4}
echo "Build directory $D"
bash buildbase.sh
python3 register36.py
python3 register36b.py
g++ -O3 -march=native -std=c++20 -Wall ../../../versions/compact/v36.cpp -o "$D/v36"
python3 builder.py shortclock
python3 packseq.py "$D/shortclock.cpp" "$D/guardpacked.cpp"
cmp "$D/shortclock.cpp" ../../sources/former_names/solver_v36b.cpp
cmp "$D/guardpacked.cpp" ../../../versions/compact/v36b.cpp
g++ -O3 -march=native -std=c++20 -Wall "$D/guardpacked.cpp" -o "$D/guardpacked"
export ORDERS="$PWD/orders"
python3 verifyruns.py graphredo
STRICT=0 python3 verifyruns.py graphfull
python3 verifyclock.py
python3 paired36.py graphredo guardpacked v27b
python3 paired36.py guardfresh guardpacked v27b
python3 paired36.py coraledge guardpacked v27b
"$D/guardpacked" <../../tests/ex/ex1.in >"$D/sample.out"
"$D/score" ../../tests/ex/ex1.in "$D/sample.out"
if [ "${1:-basic}" = basic ];then exit 0;fi
python3 gen.py coral 367943347 8
python3 gen.py kelp 366501139 8
python3 gen.py dawn 367301287 8
BINDIR="$D" python3 ../v27/shift.py 36719 8
BINDIR="$D" python3 ../v27/axes.py 36719 6
python3 verifyruns.py guardfresh coraledge,36719 graphcheck1 graphcheck2
if [ "$1" = scores ];then exit 0;fi
bash assembleb.sh shortclock guardpacked
bash guardqa.sh
if [ "$1" = time ];then
 WORKERS=3 python3 benchb.py replayFullB full shh guardpacked
 python3 stats.py replayFullB.csv
 ORDERS="$D" python3 verifyruns.py replayFullB
fi
