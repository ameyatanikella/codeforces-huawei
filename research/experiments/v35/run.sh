set -eu
python3 build.py "$1"
g++ -O3 -march=native -std=c++20 -Wall "$D/$1.cpp" -o "$D/$1"
