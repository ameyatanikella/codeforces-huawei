set -e
python3 research/experiments/pelagic/confluence.py "$1"
python3 research/experiments/tidepool/pack.py research/sources/former_names/solver_$1.cpp versions/compact/$1.cpp
g++-16 -O3 -march=native -std=c++23 versions/compact/$1.cpp -o bin/$1/$1
