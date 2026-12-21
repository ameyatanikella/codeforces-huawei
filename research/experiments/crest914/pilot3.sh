set -e
d=research/experiments/crest914
b=bin/crest914
python3 $d/$1.py
g++-16 -O3 -march=native -std=c++23 $b/$1.cpp -o $b/$1
python3 $d/bench.py $1 $2 $3 $4 base $1:1 $1:2 $1:3
python3 $d/stats.py $1
