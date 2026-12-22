set -e
clang++ -O3 -march=native -std=c++23 research/sources/former_names/solver_v62.cpp -o bin/v62
python3 research/experiments/v56/panel.py panel62 0 soft:v62 early:v62,BEGIN=.20,SHARE=.20,BEAM=20,SPAN=75 late:v62,BEGIN=.65,SHARE=.35,BEAM=64 mini:v62,BEAM=16,SHARE=.075,SPAN=52 cold:v61,WEIGHT=1.25,BUD=.38,COOL=.5,PILOTS=2 | tee research/experiments/v62/panel.log
