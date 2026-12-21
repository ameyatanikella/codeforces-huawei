set -eu
D=research/experiments/quarry
python3 $D/make.py "$@"
clang++ -O3 -march=native -std=c++23 "$D/$1.cpp" -o bin/quarry/"$1"
