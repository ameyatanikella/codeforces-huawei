set -eu
g++ -std=c++20 -O3 -Wall -march=native rankfork.cpp -o "$D/rankfork"
"$D/rankfork" "$D/forks1"
