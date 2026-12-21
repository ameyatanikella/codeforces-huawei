#!/bin/bash
set -eu
export S=../../sources/solver_v27b.cpp
python3 build.py release
diff -u "$S" ../../sources/solver_v35.cpp > v35.diff || test "$?" = 1
wc -lc ../../../versions/v35.cpp
shasum -a 256 ../../../versions/{v20,v27b,v35}.cpp ../../sources/solver_v{27b,35}.cpp > hashes.txt
g++ -O3 -march=native -std=c++20 -Wall ../../../versions/v35.cpp -o "$D/v35"
cp "$D/v35" ../../../bin/v35
