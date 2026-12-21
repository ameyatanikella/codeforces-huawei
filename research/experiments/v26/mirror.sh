set -eu
python3 mirror_make.py
for f in noCredit noRepair;do
 "${CXX:-g++}" -O3 -std=c++20 -march=native "$f.cpp" -o "$BINDIR/$f"
 "$BINDIR/$f" <../../tests/ex/ex1.in >"$BINDIR/check.out"
done
python3 mirror_gen.py 26619 5
mkdir -p "$BINDIR/mapped"
python3 mirror_bench.py mirror.csv 1.85 v20,v25,v26,noCredit,noRepair 12345 "$BINDIR"/direct/*.in "$BINDIR"/mirror/*.in
python3 mirror_audit.py |tee mirror.log
