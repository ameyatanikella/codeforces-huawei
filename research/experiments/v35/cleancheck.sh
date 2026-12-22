#!/bin/bash
set -euo pipefail
dir=$(mktemp -d /tmp/v35-replay.XXXXXXXX)
unzip -q ../../evidence/v35_evidence.zip -d "$dir"
cd "$dir"
shasum -a 256 -c SHA256SUMS > checked.log
wc -l checked.log
cd research/experiments/v35
export D="$dir/bin/v35_study" S=../../sources/former_names/solver_v27b.cpp
mkdir -p "$D"
python3 build.py release
python3 build.py release_b
python3 margin.py
shasum -a 256 -c hashes_b.txt
shasum -a 256 -c hashes.txt
g++ -O3 -march=native -std=c++20 -Wall ../../../versions/compact/v35b.cpp -o "$D/v35b"
g++ -O2 -std=c++17 ../../../scorer/local_scorer.cpp -o "$D/score"
"$D/v35b" < ../../tests/ex/ex1.in > "$D/sample.out"
"$D/score" ../../tests/ex/ex1.in "$D/sample.out"
