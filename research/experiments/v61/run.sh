set -e
D=research/experiments/v61
clang++ -O3 -march=native -std=c++23 research/sources/former_names/solver_v61.cpp -o bin/v61
python3 research/experiments/v56/panel.py panel61 3 pilots:v61 hot:v61,WEIGHT=.30,BUD=.17,COOL=.14,PILOTS=2 cold:v61,WEIGHT=1.25,BUD=.38,COOL=.5,PILOTS=2 warm:v61,WEIGHT=0,COOL=.3,BUD=.15,PILOTS=1 | tee $D/panel.log
