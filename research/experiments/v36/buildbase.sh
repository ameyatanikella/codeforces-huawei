#!/bin/bash
set -eu
mkdir -p "$D"
cmp ../../../v20.cpp ../../../versions/compact/v20.cpp
for arm in v20 v27b;do
 g++ -O3 -march=native -std=c++20 -Wall "../../../versions/compact/$arm.cpp" -o "$D/$arm"
done
g++ -O2 -std=c++17 ../../../scorer/local_scorer.cpp -o "$D/score"
