set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
set -C
g++-16 -std=c++23 -march=native -O3 -Wall "$D"/bearing_fit.cpp -o "$B"/bearing_fit
"$B"/bearing_fit "$B"/bearingS "$B"/bearingN > "$D"/bearing_fit.txt
