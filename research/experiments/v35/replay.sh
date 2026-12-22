#!/bin/bash
set -euo pipefail
# Run from the project root or extracted archive. Use a fresh directory for a replay.
cd "$(dirname "$0")"
: "${D:=$(mktemp -d /tmp/routing-v35.XXXXXXXX)}"
export D S=../../sources/former_names/solver_v27b.cpp
export BINDIR="$D"
mkdir -p "$D" ../../../bin
g++ --version
for v in v20 v27b; do g++ -O3 -march=native -std=c++20 -Wall "../../../versions/compact/$v.cpp" -o "$D/$v"; done
g++ -O2 -std=c++17 ../../../scorer/local_scorer.cpp -o "$D/score"
bash release.sh
bash release_b.sh
python3 negative.py
bash validation_b.sh
if [[ ${1:-} == all ]]; then
  python3 gen.py new 352983123 4
  python3 ../v27/shift.py 3501 4
  python3 ../v27/axes.py 3501 4
  WORKERS=4 python3 bench.py margin full shh v35b
  python3 bench.py confirm_b 2 new0,new1,new2,new3 v35b
  python3 bench.py stress_b 2 world3501/ind,world3501/risk,world3501/block,world3501/tight,world3501/mix v35b
  python3 bench.py controlled_b 2 axes3501/budget,axes3501/gain,axes3501/ties,axes3501/hazard,axes3501/roles v35b
  python3 stats.py margin.csv confirm_b.csv stress_b.csv controlled_b.csv -d
  python3 results_b.py margin confirm_b stress_b controlled_b
fi
