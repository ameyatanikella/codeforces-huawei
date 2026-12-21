#!/bin/bash
set -euo pipefail
mkdir -p /tmp/ic28
python3 pack_c.py
python3 trace_c.py
g++ -O1 -std=c++20 -march=native -Wall -fsanitize=address,undefined -fno-sanitize-recover=all verify_c.cpp -o /tmp/ic28/verify_c
/tmp/ic28/verify_c 2>&1 |tee check_c.log
grep -q '1200 small' check_c.log || exit 1
for f in release_c compact_c;do
 g++ -std=c++20 -O3 -march=native -Wall -S "$f.cpp" -o /tmp/ic28/"$f".s
 sed -E '/^[[:space:]]*\.file/d;s/_sub_I_(release_c|compact_c)\.cpp/_sub_I_solver.cpp/g;s/[[:space:]]+;/ ;/g' /tmp/ic28/"$f".s > /tmp/ic28/"$f".body
done
cmp /tmp/ic28/release_c.body /tmp/ic28/compact_c.body
echo 'assembly identical' > assembly_c.log
g++ -std=c++20 -O3 -march=native -Wall compact_c.cpp -o /tmp/ic28/v28c
g++ -std=c++17 -Wall -fsyntax-only compact_c.cpp
g++ -std=c++23 -Wall -fsyntax-only compact_c.cpp
g++ -std=c++20 -Wall -DMOCK_WIN -fsyntax-only compact_c.cpp
sed -e '/^using namespace std/i\
#define _WIN32 1
' compact_c.cpp >/tmp/ic28/win.cpp
g++ -std=c++20 -fms-extensions -fdeclspec -Wno-ignored-attributes -Wno-ignored-pragmas -fsyntax-only /tmp/ic28/win.cpp
g++ -std=c++20 -O1 -g -fsanitize=address,undefined -fno-sanitize-recover=all compact_c.cpp -o /tmp/ic28/sani
mkdir -p /tmp/ic28/special
printf '1 1 1\n0 0 1 1\n0\n0\n0\n1 1\n' > /tmp/ic28/special/one.in
printf '2 1 2000000000000\n100.000 50000 10000 10000\n100 50000 10000 10000\n0 100 100 0\n0 1 1 0\n1\n2 1\n1 2\n1 2\n' > /tmp/ic28/special/two.in
python3 bench.py smoke_c.csv .14 v20,v27b,sani 12345 ../../tests/ex/*.in /tmp/ic28/special/*.in ../../tests/tests/{prec,plant,cost,rand,risk}_{010,060,500}.in ../research_v20/improvement_holdout_inputs/dr/dr_0[12].in
python3 - <<'PY'
import csv
x=list(csv.DictReader(open('smoke_c.csv')))
print('smoke',len(x),sum(r['valid']=='1' for r in x),'valid')
assert all(r['valid']=='1' and not r['log'] for r in x)
PY
python3 oracle_c.py | tee oracle_c.log
