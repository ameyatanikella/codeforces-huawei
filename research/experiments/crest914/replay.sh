#!/bin/bash
# Run from the repository root with argument 1 or 2.
set -eu
tag="replay_$(date +%Y%m%d_%H%M%S)"
d=research/experiments/crest914
b=bin/crest914
mkdir -p "$b"
case "${1:-1}" in
  1) names=(sonar3 soundings echo914); group=crest914_; generator=fresh.py ;;
  2) names=(recurve914 strait914 price914); group=crestR2_; generator=fresh2.py; tag="round2_$tag" ;;
  *) echo "Usage: bash $0 [1|2]"; exit 2 ;;
esac
for name in undertow "${names[@]}"; do
  exe="$name"
  if [ "$name" = undertow ]; then exe=base; fi
  g++-16 -std=c++23 -O3 -march=native "versions/compact/$name.cpp" -o "$b/$exe"
done
python3 "$d/$generator"
python3 "$d/bench.py" "$tag" "$group" 0123 2.0 base "${names[@]}" base:repeat
python3 "$d/stats.py" "$tag"
python3 "$d/audit.py" "$tag"
