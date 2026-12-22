set -e
D=research/experiments/v74
python3 $D/build.py
clang++ -O3 -march=native -std=c++23 research/sources/former_names/solver_v74.cpp -o bin/v74
python3 research/experiments/v56/panel.py panel74 1 cycle:v74 direct:v74,FEEDBACK=1 inverse:v74,FEEDBACK=-1 light:v74,AMP=.055,FEEDBACK=1,REPLACE=1,KEEP=960,FROM=.54 | tee $D/panel.log
