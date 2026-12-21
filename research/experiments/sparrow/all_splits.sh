set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
g++-16 -O3 -march=native -std=c++23 "$D"/all_splits.cpp -o "$B"/all_splits
python3 "$D"/all_splits.py 75 23-51 23-75 52-75 64-75|"$B"/all_splits|tee "$D"/splits75.txt
