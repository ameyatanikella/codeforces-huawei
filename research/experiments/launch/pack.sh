set -eu
D=research/experiments/launch
for name in "$@"; do
 python3 "$D/freeze.py" "$name"
 GOAL=65030 python3 research/experiments/v36/packseq.py research/sources/solver_"$name".cpp versions/"$name".cpp
 wc -lc versions/"$name".cpp
 clang++ -std=c++23 -O3 -march=native versions/"$name".cpp -o bin/launch/"$name"
done
