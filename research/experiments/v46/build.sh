#!/bin/bash
set -euo pipefail
D=research/experiments/v46
B=bin/v46_study
R=research/results/v46
bash "$D/compile.sh" release release_readable >"$R/compile.log" 2>&1 &
a=$!
python3 research/tools/cf_local.py generate "$B/hold" --seed 46270617 --siblings 4 -j 3 > "$R/hold.log"
wait "$a"
mkdir -p "$B/gnu/out"
cp -n bin/v45_study/gnu/out/{v38_original,v36d,scorer}{,.sha256} "$B/gnu/out"
