set -euo pipefail
export BINDIR=/tmp/ic33
python3 b"$1".py
g++ -O3 -march=native -std=c++20 -Wall lab.cpp -o "$BINDIR/lab"
python3 bench.py "s$1.csv" "${3:-1.35}" "v20,v27b,$2" 12345 $(python3 cases.py "${4:-$1}")
python3 screen.py "s$1.csv"
