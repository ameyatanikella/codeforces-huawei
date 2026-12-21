#!/bin/bash
set -eu
python3 capture.py
for a in ref obs; do
 g++ -std=c++20 -O3 -march=native -Wall "$D/$a.cpp" -o "$D/$a"
done
python3 bench.py witness 1.95 dev0 ref obs
python3 witness.py | tee witness.log
