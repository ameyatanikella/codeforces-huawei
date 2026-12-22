set -eu
clang++ -std=c++23 -O3 -march=native -Wall -Wextra research/sources/former_names/solver_relay.cpp -o bin/relay/"$1"
