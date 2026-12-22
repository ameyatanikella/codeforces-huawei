set -e
D=research/experiments/v75
python3 $D/build.py
clang++ -O3 -march=native -std=c++23 research/sources/former_names/solver_v75.cpp -o bin/v75
python3 research/experiments/v56/panel.py panel75 2 blocks:v75 singles:v75,LEN=1,COUNT=64,EVERY=8192 small:v75,LEN=2,COUNT=14,EVERY=512,NOISE=1 large:v75,LEN=6,COUNT=72,EVERY=8192,NOISE=.24 | tee $D/panel.log
