#!/bin/bash
set -eu
B=bin/v43_study
g++ -std=c++23 -O1 -fsanitize=address,undefined -fno-sanitize-recover=all -DPACKED_FIELDS -DTESTING36 "-DSOLVER=\"$PWD/$B/release_readable.cpp\"" research/experiments/v38_followup/lift_test.cpp -o "$B/check_lift"
"$B/check_lift"
