set -euo pipefail
export BINDIR=${BINDIR:-/tmp/ic34}
mkdir -p "$BINDIR"
cmp base.cpp ../../sources/former_names/solver_v27b.cpp
g++ -std=c++17 -O2 ../../../scorer/local_scorer.cpp -o "$BINDIR"/score
for v in v20 v27b;do
 g++ -std=c++20 -O3 -march=native -Wall ../../../versions/compact/"$v".cpp -o "$BINDIR"/"$v"
done
python3 panels.py 0 1 2
