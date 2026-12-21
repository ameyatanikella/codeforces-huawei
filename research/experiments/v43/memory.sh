#!/bin/bash
# Run from the project root after the larger comparisons.
set -euo pipefail
D=$PWD/bin/v43_study
export D
unset ROUTE_TL ROUTE_RNG
arm=$1
report_dir=${2:-v43}
for n in v38_original v36d "$arm"; do
 for f in research/tests/ex/*.in; do
  "$D/$n" < "$f" > "$D/$n.out"
  "$D/scorer" "$f" "$D/$n.out"
 done
 f=bin/v43_study/dev/p03_s00_N497.in
 /usr/bin/time -l "$D/$n" < "$f" > "$D/$n.out" 2>"$D/$n.time"
 "$D/scorer" "$f" "$D/$n.out"
 grep -E 'real |maximum resident|peak memory' "$D/$n.time"
done
