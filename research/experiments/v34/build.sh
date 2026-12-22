set -euo pipefail
python3 pack.py
cmp base.cpp ../../sources/former_names/solver_v27b.cpp
diff -u base.cpp release.cpp >v34.diff || test $? -eq 1
for n in release compact;do
 g++ -O3 -march=native -std=c++20 -Wall -S "$n.cpp" -o "$BINDIR/$n.s"
 sed -E '/^[[:space:]]*\.file/d;s/_sub_I_(release|compact)\.cpp/_sub_I_solver.cpp/g;s/[[:space:]]+;/ ;/g' "$BINDIR/$n.s" >"$BINDIR/$n.norm"
done
cmp "$BINDIR/release.norm" "$BINDIR/compact.norm"
echo "Normalized assembly matched"
cp release.cpp ../../sources/former_names/solver_v34.cpp
cp compact.cpp ../../../versions/compact/v34.cpp
