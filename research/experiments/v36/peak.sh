#!/bin/bash
# Run from any directory. Usage: bash research/experiments/v36/peak.sh
set -euo pipefail
cd "$(dirname "$0")"
unset ROUTE_RNG ROUTE_TL
D=${D:-"$PWD/../../../bin/v36_study"}
name=${1:-v36}
input=${2:-'../research_v20/bench_shadow_holdout/shh_03_N497.in'}
test -x "$D/$name"
test -x "$D/score"
test -r "$input"
/usr/bin/time -l "$D/$name" <"$input" >"$D/peak_$name.out" 2>"peak_$name.log"
cat "peak_$name.log"
"$D/score" "$input" "$D/peak_$name.out"|tee -a "peak_$name.log"
