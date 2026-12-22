set -eu
D=research/experiments/v45
B=bin/v45_study
R=research/results/v45
g++ -std=c++23 -O1 -fsanitize=address,undefined -fno-sanitize-recover=all -DSOLVER="\"$PWD/research/sources/former_names/solver_v38_original.cpp\"" "$D/bridgeCheck.cpp" -o "$B/bridgeCheck"
"$B/bridgeCheck" > "$R/bridgeCheck.log"
cat "$R/bridgeCheck.log"
