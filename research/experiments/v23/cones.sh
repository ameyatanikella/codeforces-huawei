set -euo pipefail
export BINDIR=/tmp/ic23
python3 build15.py
g++ -O3 -march=native -std=c++20 -Wall lab.cpp -o /tmp/ic23/lab
LOG=1 python3 bench.py s15.csv 1.5 'v20,v23,lab,lab:LIFT=12:GROW=11:LIMIT=5,lab:EARLY=33:EXPL=12:GROW=9:LIFT=2,lab:EARLY=11:EXPL=16:GROW=12:LIFT=0,lab:EARLY=12:EXPL=5:GROW=4:LIMIT=7' 12345 ../research_v20/dense_confirm_inputs/*/*.in /tmp/ic23/world1/*/g*_[12].in
python3 report.py s15.csv
