set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
set -C
g++-16 -std=c++23 -march=native -O3 -Wall "$D"/tangent_cap.cpp -o "$B"/tangent_cap
"$B"/tangent_cap "$B"/tangentWest "$B"/tangentEast > "$D"/tangent_cap.txt
