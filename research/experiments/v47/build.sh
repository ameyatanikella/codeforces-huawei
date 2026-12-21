#!/bin/bash
set -euo pipefail
D=research/experiments/v47
B=bin/v47_study
R=research/results/v47
python3 "$D/freeze.py" "$1" >"$R/freeze.log"
cmp "$B/release.cpp" "bin/v46_study/$2.cpp"
bash "$D/compile.sh" release release_readable >"$R/compile.log" 2>&1 &
a=$!
python3 research/tools/cf_local.py generate "$B/dev" --seed 47571652 --siblings 4 -j 3 > "$R/hold.log"
wait "$a"
