#!/bin/sh
set -eu
cd "$(dirname "$0")"
python3 minify.py solver_v18.cpp rebuilt.cpp
cmp rebuilt.cpp solver_v18_submit.cpp
for name in solver_v17_submit solver_v18_submit; do
    "${CXX:-clang++}" -std=c++20 -O3 "$name.cpp" -o "$name"
done
"${CXX:-clang++}" -std=c++20 -O3 local_scorer.cpp -o score
cd research_v18
ln -sf ../score score
ln -sf ../solver_v17_submit solver_v17_submit
ln -sf ../solver_v18_submit solver_v18_submit
python3 generate.py
J="${J:-5}" python3 bench.py replay fresh full 24 12345 solver_v17_submit solver_v18_submit
python3 summary.py solver_v17_submit solver_v18_submit replay
