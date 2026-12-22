set -eu
D=research/experiments/launch
for name in "$@"; do
 python3 "$D/freeze.py" "$name"
 GOAL=65030 python3 research/experiments/v36/packseq.py research/sources/former_names/solver_"$name".cpp versions/compact/"$name".cpp
 wc -lc versions/compact/"$name".cpp
 clang++ -std=c++23 -O3 -march=native versions/compact/"$name".cpp -o bin/launch/"$name"
done
