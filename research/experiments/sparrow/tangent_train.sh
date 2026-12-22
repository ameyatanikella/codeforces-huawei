set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
set -C
g++-16 -std=c++23 -march=native -O3 -Wall "$D"/tangent_fit.cpp -o "$B"/tangent_fit
"$B"/tangent_fit "$B"/tangentWest "$B"/tangentEast > "$D"/tangent_fit.txt
