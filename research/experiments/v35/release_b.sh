#!/bin/bash
set -eu
export S=../../sources/former_names/solver_v27b.cpp
python3 build.py release_b
python3 margin.py
diff -u "$S" ../../sources/former_names/solver_v35b.cpp > v35b.diff || test "$?" = 1
wc -lc ../../../versions/compact/v35b.cpp
shasum -a 256 ../../../versions/compact/{v20,v27b,v35b}.cpp ../../sources/former_names/solver_v{27b,35b}.cpp > hashes_b.txt
g++ -O3 -march=native -std=c++20 -Wall ../../../versions/compact/v35b.cpp -o "$D/v35b"
cp "$D/v35b" ../../../bin/v35b
