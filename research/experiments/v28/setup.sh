#!/bin/bash
set -euo pipefail
mkdir -p "$BINDIR"
for v in v20 v27b;do
 g++ -O3 -march=native -std=c++20 -Wall ../../../versions/compact/"$v".cpp -o "$BINDIR/$v"
done
g++ -std=c++17 -O2 ../../../scorer/local_scorer.cpp -o "$BINDIR/score"
