#!/bin/bash
set -euo pipefail
mkdir -p /tmp/ic22
python3 pack.py
g++ -O1 -std=c++20 -march=native -Wall -fsanitize=address,undefined -fno-sanitize-recover=all verify.cpp -o /tmp/ic22/verify
/tmp/ic22/verify 2>&1 |tee check.log
grep -q '1200 small' check.log || exit 1
for f in candidate compact;do
 g++ -std=c++20 -O3 -march=native -Wall -S "$f.cpp" -o /tmp/ic22/"$f".s
 sed -E '/^[[:space:]]*\.file/d;s/_sub_I_(candidate|compact)\.cpp/_sub_I_solver.cpp/g;s/[[:space:]]+;/ ;/g' /tmp/ic22/"$f".s > /tmp/ic22/"$f".body
done
cmp /tmp/ic22/candidate.body /tmp/ic22/compact.body
echo 'assembly identical' > assembly.log
g++ -std=c++20 -O3 -march=native -Wall compact.cpp -o /tmp/ic22/v22
g++ -std=c++20 -Wall -DMOCK_WIN -fsyntax-only compact.cpp
sed -e '/^using namespace std/i\
#define _WIN32 1
' compact.cpp >/tmp/ic22/win.cpp
g++ -std=c++20 -fms-extensions -fdeclspec -Wno-ignored-attributes -Wno-ignored-pragmas -fsyntax-only /tmp/ic22/win.cpp
g++ -std=c++20 -O1 -g -fsanitize=address,undefined -fno-sanitize-recover=all compact.cpp -o /tmp/ic22/sani
mkdir -p /tmp/ic22/special
printf '1 1 1\n0 0 1 1\n0\n0\n0\n1 1\n' > /tmp/ic22/special/one.in
printf '2 1 2000000000000\n100.000 50000 10000 10000\n100 50000 10000 10000\n0 100 100 0\n0 1 1 0\n1\n2 1\n1 2\n1 2\n' > /tmp/ic22/special/two.in
python3 bench.py smoke.csv .14 v20,sani 12345 ../../tests/ex/*.in /tmp/ic22/special/*.in ../../tests/tests/{prec,plant,cost,rand,risk}_{010,060,500}.in ../research_v20/improvement_holdout_inputs/dr/dr_0[12].in
python3 - <<'PY'
import csv
x=list(csv.DictReader(open('smoke.csv')))
print('smoke',len(x),sum(r['valid']=='1' for r in x),'valid')
assert all(r['valid']=='1' and not r['log'] for r in x)
PY
python3 oracle.py | tee oracle.log
