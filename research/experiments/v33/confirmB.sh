set -eu
export BINDIR=/tmp/ic33
unset LOG DOSE ROUTE_TL ROUTE_RNG
python3 packC.py
g++ -std=c++20 -march=native -O3 -Wall compactC.cpp -o "$BINDIR/v33c"
python3 freshB.py
python3 shift.py 339 4
date
python3 bench.py confirmB.csv 1.95 v20,v27b,v33b,v33c 12345 /tmp/ic33/proxyB[0-3]/*.in /tmp/ic33/world339/*/*.in
python3 evaluate.py confirmB.csv |tee evalB.log
python3 pairedC.py confirmB.csv |tee breakdownC.log
python3 pairedB.py confirmB.csv |tee breakdownB.log
date
