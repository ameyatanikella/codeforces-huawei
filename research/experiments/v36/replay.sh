#!/bin/bash
# Use in a fresh extraction. No user interface, network or submission.
set -euo pipefail
cd "$(dirname "$0")"
unset ROUTE_TL ROUTE_RNG
export D="$(mktemp -d "${TMPDIR:-/tmp}/replay36.XXXXXXXX")"
export S=../../sources/former_names/solver_v27b.cpp
export WORKERS=${WORKERS:-4}
echo "Build directory $D"
bash buildbase.sh
python3 register36.py
python3 builder.py v0release
python3 pack.py "$D/v0release.cpp" "$D/v0assembly.cpp"
cmp "$D/v0release.cpp" ../../sources/former_names/solver_v36.cpp
cmp "$D/v0assembly.cpp" ../../../versions/compact/v36.cpp
g++ -O3 -march=native -std=c++20 -Wall "$D/v0assembly.cpp" -o "$D/v36"
python3 post36.py
export ORDERS="$PWD/orders"
python3 verifyruns.py stagecheck1 standard1 standard2
python3 paired36.py stagecheck1 v0assembly
python3 paired36.py coast1 vcurr
"$D/v36" <../../tests/ex/ex1.in >"$D/example.out"
"$D/score" ../../tests/ex/ex1.in "$D/example.out"
if [ "${1:-basic}" = basic ];then exit 0;fi
python3 gen.py coast 362909887 4
python3 gen.py delta 362341967 4
BINDIR="$D" python3 ../v27/shift.py 36387 8
BINDIR="$D" python3 ../v27/axes.py 36387 6
python3 verifyruns.py coast1 fresh1 alter1,36387
if [ "$1" = scores ];then exit 0;fi
bash assemble.sh v0release v0assembly
cp "$D/v0assembly.cpp" "$D/v36.cpp"
cp "$D/v0assembly.mock" "$D/v36.mock"
bash checkpointqa.sh
bash ubsan.sh v0release
bash build.sh rapid hist fullhist
python3 specimen.py
if [ "$1" = time ];then
 WORKERS=4 python3 bench.py replayFull full shh v36
 python3 stats.py replayFull.csv
 ORDERS="$D" python3 verifyruns.py replayFull
fi
