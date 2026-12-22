#!/bin/bash
set -euo pipefail
mkdir -p "$D"
cd ../../..
cmp versions/compact/v27b.cpp research/experiments/v27/compact_b.cpp
cmp research/sources/former_names/solver_v27b.cpp research/experiments/v27/release_b.cpp
for arm in v20 v26b v27b v35b; do
 g++ -O3 -march=native -std=c++20 -Wall versions/compact/$arm.cpp -o "$D/$arm"
done
g++ -O2 -std=c++17 scorer/local_scorer.cpp -o "$D/score"
cd research/experiments/v36
python3 gen.py study 360089091 4
BINDIR="$D" python3 ../v27/shift.py 36251 8
BINDIR="$D" python3 ../v27/axes.py 36251 6
