#!/bin/bash
# Build the fixed compact program and verify the surrounding route machinery.
set -euo pipefail
cd "$(dirname "$0")"
export D="$(cd ../../.. && pwd)/bin/v36_study" S=../../sources/former_names/solver_v27b.cpp
source low_power_check.sh
unset ROUTE_TL ROUTE_RNG
name=${1:?candidate}
python3 candidate_next37.py "$name" --verify
src="$D/v37/$name.cpp"
text="$D/v37/readable_$name.cpp"
# The builder can include optional tuning variables. candidate_next37 --verify
# already verifies the exact frozen options, inverse tokens and file hashes.
test -s "$text"
p="packed_${name}"
q="cxx23_${name}"
h="clear_${name}"
g++ -O3 -march=native -std=c++20 -Wall "$src" -o "$D/$p"
g++ -O3 -march=native -std=c++23 -Wall "$src" -o "$D/$q"
g++ -O3 -march=native -std=c++20 -Wall "$text" -o "$D/$h"
for sample in ../../tests/ex/*.in;do
 for exe in "$p" "$q" "$h";do
   b="$D/${exe}_sample"
   "$D/$exe" <"$sample" >"$b.out" 2>"$b.err"
   test ! -s "$b.err"
   "$D/score" "$sample" "$b.out" >"$b.score"
   grep 'valid: yes' "$b.score"
   grep 'points:' "$b.score"
   cmp "$D/${p}_sample.out" "$b.out"
 done
done
python3 exact36.py "tiny_$name" "$p" "$q" "$h"
python3 - "tiny_$name.csv" <<'PY'
import csv,collections,sys
seen=collections.defaultdict(list)
for row in csv.DictReader(open(sys.argv[1])):seen[row['test']].append(row['sha256'])
assert len(seen)==120 and all(len(s)==3 and len(set(s))==1 for s in seen.values())
print('Exact on 120 small cases with byte-identical output in the three builds')
PY
bash audit36.sh "v37/readable_$name"
wc -lc "$src"
shasum -a 256 "$src" "$text"
echo 'Panel candidate passed'
