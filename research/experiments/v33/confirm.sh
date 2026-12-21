set -eu -o pipefail
export BINDIR=/tmp/ic33
unset LOG DOSE ROUTE_TL ROUTE_RNG
python3 pack.py
g++ -O3 -std=c++20 -march=native -Wall compact.cpp -o "$BINDIR/v33"
date
python3 bench.py confirm.csv 2 v20,v27b,v33 12345 /tmp/ic33/proxy[0-3]/*.in /tmp/ic33/world33/*/*.in /tmp/ic33/axes33353/*/*.in
python3 screen.py confirm.csv
date
