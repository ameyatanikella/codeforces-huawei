#!/bin/bash
set -euo pipefail
export BINDIR="$D"
python3 verify_b.py
g++ -O1 -std=c++20 -march=native -Wall -fsanitize=address,undefined -fno-sanitize-recover=all -I../v27 "$D"/verify.cpp -o "$D"/verify
"$D/verify" 2>&1 | tee check_b.log
grep -q '1200 small' check_b.log
python3 oracle_b.py | tee oracle_b.log
for f in ../../sources/former_names/solver_v35b.cpp ../../../versions/compact/v35b.cpp; do
 a=$(basename "$f" .cpp)
 g++ -std=c++20 -O3 -march=native -Wall -S "$f" -o "$D/$a.s"
 sed -E '/^[[:space:]]*\.file/d;s/_sub_I_(solver_v35b|v35b)\.cpp/_sub_I_solver.cpp/g;s/[[:space:]]+;/ ;/g' "$D/$a.s" > "$D/$a.body"
done
cmp "$D/solver_v35b.body" "$D/v35b.body"
echo 'assembly identical'
g++ -std=c++17 -Wall -fsyntax-only ../../../versions/compact/v35b.cpp
g++ -std=c++23 -Wall -fsyntax-only ../../../versions/compact/v35b.cpp
g++ -std=c++20 -Wall -DMOCK_WIN -fsyntax-only ../../../versions/compact/v35b.cpp
sed -e '/^using namespace std/i\
#define _WIN32 1
' ../../../versions/compact/v35b.cpp > "$D/win.cpp"
g++ -std=c++20 -fms-extensions -fdeclspec -Wno-ignored-attributes -Wno-ignored-pragmas -fsyntax-only "$D/win.cpp"
g++ -std=c++20 -O1 -g -fsanitize=address,undefined -fno-sanitize-recover=all ../../../versions/compact/v35b.cpp -o "$D/sani"
mkdir -p "$D/smoke"
cp ../../tests/ex/ex1.in ../../tests/tests/{cost,prec,rand,risk,plant}_{010,060,500}.in "$D/smoke"
cp ../research_v20/bench_shadow_holdout/shh_{01,10,12,17,25}_*.in "$D/smoke"
python3 bench.py sanity_b .25 smoke sani v35b
python3 - <<'PY'
from pathlib import Path
import os,csv
a=list(csv.DictReader(open('sanity_b.csv')))
assert len(a)==84 and all(r['valid']=='1' for r in a)
assert not any(x.stat().st_size for x in Path(os.environ['D'],'sanity_b').glob('*.err'))
print('smoke',len(a),'valid, no diagnostics')
PY
