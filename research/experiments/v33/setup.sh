set -e
export BINDIR=/tmp/ic33
mkdir -p "$BINDIR"
for v in v20 v27b; do g++ -std=c++20 -march=native -O3 -Wall ../../../versions/compact/$v.cpp -o "$BINDIR/$v";done
g++ -std=c++17 -O2 ../../../scorer/local_scorer.cpp -o "$BINDIR/score"
python3 fresh.py
python3 shift.py 33 8
python3 axes.py 33353 6
