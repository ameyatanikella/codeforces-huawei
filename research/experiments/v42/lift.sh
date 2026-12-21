set -eu
B=bin/v42_study
name=${1:-release}
g++ -std=c++23 -O1 -fsanitize=address,undefined -fno-sanitize-recover=all -DPACKED_FIELDS -DTESTING36 "-DSOLVER=\"$PWD/$B/${name}_readable.cpp\"" research/experiments/v38_followup/lift_test.cpp -o "$B/check_lift_$name"
"$B/check_lift_$name"
