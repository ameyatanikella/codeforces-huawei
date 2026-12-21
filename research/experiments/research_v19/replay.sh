#!/bin/sh
set -eu
cd "$(dirname "$0")"
python3 generate_fresh.py
python3 build_holdout.py
"${CXX:-clang++}" -std=c++20 -O3 ../../local_scorer.cpp -o score
J="${J:-6}" python3 bench.py replay fresh full 24 12345 \
    release17 holdout2_8 holdout3_4 holdout4_2
