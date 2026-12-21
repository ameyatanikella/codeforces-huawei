set -euo pipefail
D=research/experiments/v45
R=research/results/v45
B=bin/v45_study
g++ -std=c++23 -O1 -fsanitize=address,undefined -fno-sanitize-recover=all -DSOLVER="\"$PWD/$B/span8_readable.cpp\"" "$D/spanCheck.cpp" -o "$B/spanCheck"
"$B/spanCheck" >"$R/spanCheck.log"
cat "$R/spanCheck.log"
