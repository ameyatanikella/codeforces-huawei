set -e
D=research/experiments/v70
python3 $D/build.py
clang++ -O3 -march=native -std=c++23 -DCHECK_FLIP research/sources/former_names/solver_v70.cpp -o bin/v70
python3 research/experiments/v56/panel.py panel70 3 middle:v70 early:v70,FLIP=.01,SPAN=.55 late:v70,FLIP=.56,SPAN=1 frequent:v70,FLIP=.24,SPAN=.13 | tee $D/panel.log
