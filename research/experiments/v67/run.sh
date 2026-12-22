set -e
clang++ -O3 -march=native -std=c++23 research/sources/former_names/solver_v67.cpp -o bin/v67
python3 research/experiments/v56/panel.py panel67 0 penalty:v67 reinforce:v67,STEP=-40 light:v67,STEP=20,START=.33 contrast:v67,STEP=110,DECAY=.4,EPOCH=.04 | tee research/experiments/v67/panel.log
