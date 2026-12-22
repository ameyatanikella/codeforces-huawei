#!/bin/bash
# Rebuild the fixed code given to the submitter, including both language modes.
set -eu
cd "$(dirname "$0")"
export D="$(cd ../../.. && pwd)/bin/v36_study"
export S=../../sources/former_names/solver_v27b.cpp
unset ROUTE_TL ROUTE_RNG
python3 send36d.py --verify
cmp release/v36d.cpp ../../../versions/compact/v36d.cpp
cmp "$D/candidatec/rotary.cpp" ../../../versions/compact/v36d.cpp
g++ -O3 -march=native -std=c++23 -Wall ../../../versions/compact/v36d.cpp -o "$D/v36d23"
g++ -O3 -march=native -std=c++20 -Wall ../../../versions/compact/v36d.cpp -o "$D/v36d"
cp "$D/v36d" ../../../bin/v36d
g++ -O3 -march=native -std=c++20 -Wall ../../sources/former_names/solver_v36d.cpp -o "$D/v36d_readable"
for sample in ../../tests/ex/*.in;do
 for arm in v36d23 v36d v36d_readable;do
   target="$D/check36d_${arm}_$(basename "$sample")"
   "$D/$arm" <"$sample" >"$target.out" 2>"$target.err"
   test ! -s "$target.err"
   "$D/score" "$sample" "$target.out" >"$target.score"
   grep -E 'points:|valid:' "$target.score"
 done
 cmp "$D/check36d_v36d_$(basename "$sample").out" "$D/check36d_v36d_readable_$(basename "$sample").out"
done
echo "Both C++ modes and original readable matched on the public examples."
bash audit36.sh rotary
python3 - <<'END'
from pathlib import Path
import os
D=Path(os.environ['D'])
h=Path('audit36.cpp').read_text()
part=Path('checkpivot.inc').read_text().replace('. Evaluated %lld exact pairs.', '.').replace(',test.combos);',');')
(D/'test_rotary.cpp').write_text(h[:h.index('static void inspectSmall()')]+h[h.index('static bool precedence('):h.index('static void inspectMove(')]+part)
END
g++ -O1 -std=c++20 -DPACKED_FIELDS -DSOLVER="\"$D/rotary.cpp\"" -fsanitize=address,undefined -fno-sanitize-recover=all "$D/test_rotary.cpp" -o "$D/test_rotary"
"$D/test_rotary"
python3 exact36.py tiny36d v36d v36d23 v36d_readable
python3 - <<'PY'
import csv,collections
outs=collections.defaultdict(set)
for row in csv.DictReader(open('tiny36d.csv')):outs[row['test']].add(row['sha256'])
assert len(outs)==120 and all(len(v)==1 for v in outs.values())
print('All 120 tiny solution files were byte-identical in both compact modes and the readable build.')
PY
wc -lc ../../../versions/compact/v36d.cpp
shasum -a 256 ../../../versions/compact/v36d.cpp ../../sources/former_names/solver_v36d.cpp
