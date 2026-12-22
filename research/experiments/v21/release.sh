#!/bin/bash
set -eu
cmp ../../../v20.cpp ../../../versions/compact/v20.cpp
test -s assembly.log
grep -q 'small DP' check.log
cp compact.cpp ../../../versions/compact/v21.cpp
cp candidate.cpp ../../sources/former_names/solver_v21.cpp
g++ -O3 -march=native -std=c++20 -Wall ../../../versions/compact/v21.cpp -o ../../../bin/v21
cp ../../../bin/v21 /tmp/ic21/v21
wc -lc ../../../versions/compact/v21.cpp
shasum -a 256 ../../../versions/compact/v21.cpp
diff -u base.cpp candidate.cpp >v21.diff || true
for x in v20 v21; do
 for n in 1 2; do
  /tmp/ic21/$x < ../../tests/ex/ex$n.in > /tmp/ic21/$x.$n.out
  cat /tmp/ic21/$x.$n.out
  /tmp/ic21/score ../../tests/ex/ex$n.in /tmp/ic21/$x.$n.out |grep -E 'valid:|points:'
 done
done
python3 bench.py holdout.csv 2 v20,v21 12345 /tmp/ic21/hold[1234]/*.in
python3 report.py holdout.csv
python3 audit.py holdout.csv
for x in v20 v21; do
 /usr/bin/time -l /tmp/ic21/$x < ../../tests/tests/cost_500.in >/tmp/ic21/mem$x.out 2>mem$x.log || cat mem$x.log
 /tmp/ic21/score ../../tests/tests/cost_500.in /tmp/ic21/mem$x.out |grep -E 'valid:|points:'
 head -5 mem$x.log
done
python3 bench.py full.csv full v20,v21 12345 ../research_v20/bench_shadow_holdout/*.in
python3 report.py full.csv
