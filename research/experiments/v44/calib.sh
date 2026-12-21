#!/bin/bash
set -eu
B=bin/v44_study
python3 research/experiments/v44/probe.py
sed 's/3145728/6291456/g' "$B/probe.cpp" > "$B/probe2.cpp"
for label in probe probe2; do g++ -std=c++23 -O3 -march=native -DMOCK_WIN "$B/$label.cpp" -o "$B/$label"; done
for label in probe probe2; do for i in 1 2 3; do "$B/$label"; echo; done; done
