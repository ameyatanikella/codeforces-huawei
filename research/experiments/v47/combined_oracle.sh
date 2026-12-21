#!/bin/bash
set -eu
D=research/experiments/v47
B=bin/v47_study
g++ -std=c++23 -O1 -DPACKED_FIELDS -DTESTING36 -DSOLVER="\"$PWD/$B/combined_readable.cpp\"" -fsanitize=address,undefined -fno-sanitize-recover=all "$D/marketcheck.cpp" -o "$B/marketcheck"
"$B/marketcheck"
