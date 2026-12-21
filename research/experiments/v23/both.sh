shopt -s nullglob
set -euo pipefail
export BINDIR=/tmp/ic23
python3 build14.py
g++ -O3 -march=native -std=c++20 -Wall lab.cpp -o "$BINDIR/lab"
LOG=1 python3 bench.py s14.csv 1.75 "v20,v22,lab,lab:BACK=0:CHANCE=4:KEEP=1.4:TOLL=.15,lab:CHANCE=9:TOP=1:MODE=1:FACTOR=1.55:KEEP=1.5,lab:BACK=7:CHANCE=5:PR=.02:LIVE=.9:ACT=1:CONF=.7:TAX=0,lab:BACK=4:EXTRA=.84:FACTOR=1.1:SCAN=1:KEEP=1.2:TOLL=.2:CHANCE=5" 12345 ../research_v20/bench_shadow_r5/*.in ../research_v20/{sparse,dense}_confirm_inputs/*/*3.in "$BINDIR"/world1/*/g*_[1357].in
python3 report.py s14.csv
