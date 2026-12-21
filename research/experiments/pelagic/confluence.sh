set -e
python3 research/experiments/pelagic/confluence.py "$1"
python3 research/experiments/tidepool/pack.py research/sources/solver_$1.cpp versions/$1.cpp
g++-16 -O3 -march=native -std=c++23 versions/$1.cpp -o bin/$1/$1
