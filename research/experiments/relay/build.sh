set -eu
clang++ -std=c++23 -O3 -march=native -Wall -Wextra research/sources/solver_relay.cpp -o bin/relay/"$1"
