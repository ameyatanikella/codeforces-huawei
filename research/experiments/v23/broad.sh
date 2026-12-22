#!/bin/bash
set -euo pipefail
export BINDIR=${BINDIR:-/tmp/ic23}
python3 build17.py
g++ -O3 -march=native -std=c++20 -Wall lab.cpp -o "$BINDIR/lab"
for v in v15 v16 v17 v18 v21 dg;do
 f=../../../versions/compact/$v.cpp
 if [[ "$v" = dg ]];then f=../research_family/solver_v17_densegate_submit.cpp;fi
 g++ -O3 -march=native -std=c++20 "$f" -o "$BINDIR/$v"
done
python3 broader.py
python3 bench.py broad.csv 2 'v20,v15,v16,v17,dg,v18,v21,v22,v23,lab,lab:GR=256:GT=1.18:LIMIT=4:GROW=6,lab:GR=1000000000' 12345 "$BINDIR"/broad?/*.in
python3 report.py broad.csv
