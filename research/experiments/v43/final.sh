#!/bin/bash
set -eu
D=research/experiments/v43
B=bin/v43_study
R=research/results/v43
shasum -a 256 -c "$R"/hashes.log
cmp "$B"/release.cpp versions/compact/v43.cpp
cmp "$B"/release bin/v43
for tag in fresh shadow slope;do
 case $tag in
 fresh) dir="$B/test";tl=2.0;rep=ROUTE_TL=2.0;;
 shadow) dir=research/experiments/research_v20/bench_shadow_holdout;tl=default;rep=ROUTE_RNG=12345;;
 slope) dir=bin/v36_study/slope;tl=2.0;rep=ROUTE_TL=2.0;;
 esac
 python3 "$D"/panel.py "$tag" "$dir" "$tl" 8 0 v38_original v36d release v38_original:"$rep"
 python3 "$D"/report.py "$tag" >"$R"/"$tag".log
 cat "$R"/"$tag".log
done
if test -s "$R"/small.log && grep -q '120 compact and readable orders agree' "$R"/small.log;then
 bash "$D"/memory.sh release >"$R"/smoke.log
 cat "$R"/small.log >>"$R"/smoke.log
else
 bash "$D"/smoke.sh release >"$R"/smoke.log
fi
tail -9 "$R"/smoke.log
