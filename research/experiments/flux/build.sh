set -eu
D=research/experiments/flux
for f in "$@"; do
 clang++ -std=c++23 -O3 -march=native -Wall "$D/$f.cpp" -o bin/flux/"$f"
done
