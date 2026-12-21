set -eu
export BINDIR=/tmp/ic27
python3 b"$1".py
g++ -O3 -march=native -std=c++20 -Wall lab.cpp -o "$BINDIR/lab"
for v in v20 v26b lab;do "$BINDIR/$v" <../../tests/ex/ex1.in >"$BINDIR/check";done
LOG=1 python3 bench.py "s$1.csv" "${3:-1.5}" "v20,v26b,$2" 12345 $(python3 mixset.py "${4:-$1}")
python3 screen.py "s$1.csv"
