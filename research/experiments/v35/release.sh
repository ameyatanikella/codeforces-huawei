#!/bin/bash
set -eu
export S=../../sources/former_names/solver_v27b.cpp
python3 build.py release
diff -u "$S" ../../sources/former_names/solver_v35.cpp > v35.diff || test "$?" = 1
wc -lc ../../../versions/compact/v35.cpp
shasum -a 256 ../../../versions/compact/{v20,v27b,v35}.cpp ../../sources/former_names/solver_v{27b,35}.cpp > hashes.txt
g++ -O3 -march=native -std=c++20 -Wall ../../../versions/compact/v35.cpp -o "$D/v35"
cp "$D/v35" ../../../bin/v35
