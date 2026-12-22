#!/bin/bash
# Run from project root after timing. Does not run the GNU container or time -l.
set -euo pipefail
D=research/experiments/v39
B=bin/v39_study
R=research/results/v39
python3 "$D/join_test.py" "$B/paired_readable.cpp" | tee "$R/joins.log"
python3 "$D/check.py" "$B/paired_readable.cpp" | tee "$R/sanitizer.log"
g++ -std=c++23 -O1 -fsanitize=address,undefined -fno-sanitize-recover=all -DPACKED_FIELDS -DTESTING36 "-DSOLVER=\"$PWD/research/sources/former_names/solver_v39.cpp\"" research/experiments/v38_followup/lift_test.cpp -o "$B/check_lift"
"$B/check_lift" | tee "$R/lift.log"
python3 "$D/verify.py" "$B/paired_readable.cpp" "$B/paired.cpp" | tee "$R/fixed.log"
D="$B" bash research/experiments/v36/checkwin.sh paired
echo 'Windows timer syntax check passed.'
wc -lc "$B/paired.cpp"
shasum -a 256 versions/compact/v38_original.cpp versions/compact/v36d.cpp "$B/paired.cpp" "$B/paired_readable.cpp" | tee "$R/hashes.log"
python3 "$D/report.py" trial suffix confirm shadow | tee "$R/repeats.log"
