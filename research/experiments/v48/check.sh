#!/bin/bash
set -euo pipefail
D=research/experiments/v48
B=bin/v48_study
src="$PWD/$B/${1}_readable.cpp"
name=$2
g++ -std=c++23 -O1 -DPACKED_FIELDS -DTESTING36 -DSOLVER="\"$src\"" -fsanitize=address,undefined -fno-sanitize-recover=all "$D/$name.cpp" -o "$B/$name"
"$B/$name"
