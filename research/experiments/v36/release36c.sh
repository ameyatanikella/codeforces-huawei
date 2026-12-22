#!/bin/bash
# Rebuild the fixed code given to the submitter, including both language modes.
set -eu
cd "$(dirname "$0")"
export D="$(cd ../../.. && pwd)/bin/v36_study"
export S=../../sources/former_names/solver_v27b.cpp
unset ROUTE_TL ROUTE_RNG
python3 candidatec.py --verify
cmp "$D/cfdev/onset01/blue2.cpp" ../../sources/former_names/solver_v36c.cpp
cmp "$D/candidatec/blue2.cpp" ../../../versions/compact/v36c.cpp
g++ -O3 -march=native -std=c++23 -Wall ../../../versions/compact/v36c.cpp -o "$D/v36c23"
g++ -O3 -march=native -std=c++20 -Wall ../../../versions/compact/v36c.cpp -o "$D/v36c"
cp "$D/v36c" ../../../bin/v36c
g++ -O3 -march=native -std=c++20 -Wall ../../sources/former_names/solver_v36c.cpp -o "$D/v36c_readable"
for sample in ../../tests/ex/*.in;do
 for arm in v36c23 v36c v36c_readable;do
   target="$D/check36c_${arm}_$(basename "$sample")"
   "$D/$arm" <"$sample" >"$target.out" 2>"$target.err"
   test ! -s "$target.err"
   "$D/score" "$sample" "$target.out" >"$target.score"
   grep -E 'points:|valid:' "$target.score"
 done
 cmp "$D/check36c_v36c_$(basename "$sample").out" "$D/check36c_v36c_readable_$(basename "$sample").out"
done
echo "Both C++ modes and original readable matched on the public examples."
bash audit36.sh blue2
python3 exact36.py tiny36c v36c v36c23 v36c_readable
python3 - <<'PY'
import csv,collections
outs=collections.defaultdict(set)
for row in csv.DictReader(open('tiny36c.csv')):outs[row['test']].add(row['sha256'])
assert len(outs)==120 and all(len(v)==1 for v in outs.values())
print('All 120 tiny solution files were byte-identical in both compact modes and the readable build.')
PY
wc -lc ../../../versions/compact/v36c.cpp
shasum -a 256 ../../../versions/compact/v36c.cpp ../../sources/former_names/solver_v36c.cpp
