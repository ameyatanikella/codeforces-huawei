set -e
D=research/experiments/v72
python3 $D/build.py
clang++ -O3 -march=native -std=c++23 research/sources/former_names/solver_v72.cpp -o bin/v72
python3 research/experiments/v56/panel.py panel72 2 cycle:v72 big:v72,CYC=2,AMP=-.32 cost:v72,CYC=0,AMP=-.22 gain:v72,CYC=0,AMP=.22 | tee $D/panel.log
