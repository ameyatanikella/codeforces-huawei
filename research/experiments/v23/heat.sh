set -euo pipefail
export BINDIR=/tmp/ic23
python3 build16.py
g++ -O3 -march=native -std=c++20 -Wall lab.cpp -o /tmp/ic23/lab
python3 bench.py s16.csv 1.6 'v20,v23,lab,lab:GR=32:GT=.83:NOISE=0:GN=0,lab:GR=24:GT=1.25:LEN=11,lab:GR=64:GN=.4:GT=.63:TOSS=1,lab:GR=256:LEN=14:GT=1.25:NOISE=0' 12345 $(python3 inst.py 2 16) /tmp/ic23/world1/*/g*_[024].in
python3 report.py s16.csv
