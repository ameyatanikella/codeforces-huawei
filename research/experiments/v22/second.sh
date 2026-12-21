set -euo pipefail
export BINDIR=/tmp/ic22
python3 dualpack.py
g++ -O3 -march=native -std=c++20 -Wall dualcompact.cpp -o "$BINDIR/dual"
shasum -a 256 dual.cpp dualcompact.cpp >dual.txt
python3 second.py
python3 bench.py second.csv 2 v20,v21,v22,dual 12345 "$BINDIR"/second/{proxy,other,shift}*/*.in
python3 report.py second.csv
python3 quality.py second.csv
