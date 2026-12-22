#!/bin/bash
set -euo pipefail
B=bin/v38_reconnect
for file in research/sources/former_names/solver_v38_original.cpp research/sources/former_names/solver_v38.cpp "$B/v38b_readable.cpp"; do
 echo "$file"
 g++ -std=c++23 -O1 -fsanitize=address,undefined -fno-sanitize-recover=all -DPACKED_FIELDS -DTESTING36 "-DSOLVER=\"$PWD/$file\"" research/experiments/v38_followup/lift_test.cpp -o "$B/check_lift"
 "$B/check_lift"
done
