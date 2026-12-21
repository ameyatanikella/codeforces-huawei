#!/bin/bash
set -euo pipefail
mkdir -p /tmp/ic33
python3 packB.py
python3 traceB.py
g++ -O1 -std=c++20 -march=native -Wall -fsanitize=address,undefined -fno-sanitize-recover=all verifyB.cpp -o /tmp/ic33/verifyB
/tmp/ic33/verifyB 2>&1 |tee checkB.log
grep -q '1200 small' checkB.log || exit 1
for f in releaseB compactB;do
 g++ -std=c++20 -O3 -march=native -Wall -S "$f.cpp" -o /tmp/ic33/"$f".s
 sed -E '/^[[:space:]]*\.file/d;s/_sub_I_(releaseB|compactB)\.cpp/_sub_I_solver.cpp/g;s/[[:space:]]+;/ ;/g' /tmp/ic33/"$f".s > /tmp/ic33/"$f".body
done
cmp /tmp/ic33/releaseB.body /tmp/ic33/compactB.body
echo 'assembly identical' > assemblyB.log
g++ -std=c++20 -O3 -march=native -Wall compactB.cpp -o /tmp/ic33/v33b
g++ -std=c++17 -Wall -fsyntax-only compactB.cpp
g++ -std=c++23 -Wall -fsyntax-only compactB.cpp
g++ -std=c++20 -Wall -DMOCK_WIN -fsyntax-only compactB.cpp
sed -e '/^using namespace std/i\
#define _WIN32 1
' compactB.cpp >/tmp/ic33/win.cpp
g++ -std=c++20 -fms-extensions -fdeclspec -Wno-ignored-attributes -Wno-ignored-pragmas -fsyntax-only /tmp/ic33/win.cpp
g++ -std=c++20 -O1 -g -fsanitize=address,undefined -fno-sanitize-recover=all compactB.cpp -o /tmp/ic33/sani
mkdir -p /tmp/ic33/special
printf '1 1 1\n0 0 1 1\n0\n0\n0\n1 1\n' > /tmp/ic33/special/one.in
printf '2 1 2000000000000\n100.000 50000 10000 10000\n100 50000 10000 10000\n0 100 100 0\n0 1 1 0\n1\n2 1\n1 2\n1 2\n' > /tmp/ic33/special/two.in
python3 bench.py smokeB.csv .14 v20,v27b,sani 12345 ../../tests/ex/*.in /tmp/ic33/special/*.in ../../tests/tests/{prec,plant,cost,rand,risk}_{010,060,500}.in ../research_v20/improvement_holdout_inputs/dr/dr_0[12].in
python3 - <<'PY'
import csv
x=list(csv.DictReader(open('smokeB.csv')))
print('smoke',len(x),sum(r['valid']=='1' for r in x),'valid')
assert all(r['valid']=='1' and not r['log'] for r in x)
PY
python3 oracleB.py | tee oracleB.log
