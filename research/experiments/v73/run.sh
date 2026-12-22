set -e
D=research/experiments/v73
python3 $D/build.py
clang++ -O3 -march=native -std=c++23 research/sources/former_names/solver_v73.cpp -o bin/v73
python3 research/experiments/v56/panel.py panel73 0 project:v73 tight:v73,PASSES=3,PROJ=.48 loose:v73,RANGE=4 guided:v73,RANGE=12,PROJ=.56 | tee $D/panel.log
