set -eu
D=research/experiments/v45
B=bin/v45_study
g++ -std=c++23 -O1 -g -fsanitize=address,undefined -fno-sanitize-recover=all -DSOLVER="\"$PWD/$B/$1.cpp\"" "$D/oracle.cpp" -o "$B/oracle" && "$B/oracle"
