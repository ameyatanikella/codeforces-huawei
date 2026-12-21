#!/bin/bash
set -eu
D=research/experiments/v47
B=bin/v47_study
g++ -std=c++23 -O1 -DPACKED_FIELDS -DTESTING36 -DSOLVER="\"$PWD/$B/grad_readable.cpp\"" -fsanitize=address,undefined -fno-sanitize-recover=all "$D/scorecheck.cpp" -o "$B/scorecheck"
"$B/scorecheck"
