set -eu
export BINDIR=/tmp/ic33
python3 b9.py
g++ -O3 -std=c++20 -march=native -Wall lab.cpp -o "$BINDIR/lab"
python3 bench.py s9.csv 1.75 'v20,v27b,lab,lab:MASS=0,lab:DIRECT=1.12:WHEN=.46' 12345 /tmp/ic27/proxyF[01]/*.in
python3 screen.py s9.csv
python3 evaluate.py s9.csv
