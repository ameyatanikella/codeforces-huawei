#!/bin/bash
set -eu
D=research/experiments/v42
B=bin/v42_study
R=research/results/v42
python3 "$D"/band.py
g++ -std=c++23 -march=native -O3 "$B"/polish.cpp -o "$B"/polish
python3 "$D"/replay_test.py confirm band_scan 3_48_.018 4_96_.018 6_72_.018 | tee "$R"/band_scan.log
