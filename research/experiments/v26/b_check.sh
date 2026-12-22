set -euo pipefail
export BINDIR="${BINDIR:-/tmp/ic26}"
unset LOG ROUTE_RNG ROUTE_TL DOSE
python3 pack_b.py
for f in noRepair compact_b;do
 g++ -std=c++20 -O3 -march=native -Wall -S "$f.cpp" -o "$BINDIR/$f.s"
 sed -E '/^[[:space:]]*\.file/d;s/_sub_I_(noRepair|compact_b)\.cpp/_sub_I_solver.cpp/g;s/[[:space:]]+;/ ;/g' "$BINDIR/$f.s" > "$BINDIR/$f.body"
done
cmp "$BINDIR/noRepair.body" "$BINDIR/compact_b.body"
echo 'Alternative matches noRepair assembly'
g++ -std=c++20 -O3 -march=native -Wall compact_b.cpp -o "$BINDIR/v26b"
g++ -std=c++20 -Wall -DMOCK_WIN -fsyntax-only compact_b.cpp
sed -e '/^using namespace std/i\
#define _WIN32 1
' compact_b.cpp >"$BINDIR/win_b.cpp"
g++ -std=c++20 -fms-extensions -fdeclspec -Wno-ignored-attributes -Wno-ignored-pragmas -fsyntax-only "$BINDIR/win_b.cpp"
g++ -std=c++20 -O1 -g -fsanitize=address,undefined -fno-sanitize-recover=all compact_b.cpp -o "$BINDIR/sanib"
python3 bench.py smoke_b.csv .14 v20,v25,sanib 12345 ../../tests/ex/*.in "$BINDIR"/special/*.in ../../tests/tests/{prec,plant,cost,rand,risk}_{010,060,500}.in ../research_v20/improvement_holdout_inputs/dr/dr_0[12].in
python3 - <<'PY'
import csv
r=list(csv.DictReader(open('smoke_b.csv')))
assert len(r)==60 and all(x['valid']=='1' and not x['log'] for x in r)
print('Smoke checks',len(r))
PY
python3 oracle_b.py
cp compact_b.cpp ../../../versions/compact/v26b.cpp
cp release_b.cpp ../../sources/former_names/solver_v26b.cpp
cp "$BINDIR"/v26b ../../../bin/v26b
for v in v20 v25 v26 v26b;do "$BINDIR/$v" < ../../tests/ex/ex1.in >"$BINDIR/outb";done
python3 default_b.py
python3 verify_b.py
python3 paired_b.py standard_b.csv
