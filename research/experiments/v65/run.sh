set -e
clang++ -O3 -march=native -std=c++23 research/sources/former_names/solver_v65.cpp -o bin/v65
python3 research/experiments/v56/panel.py panel65 3 soft:v65 safe:v65,FROM=.55,PERIOD=.085,MULT=5,REPLACE=1,KEEP=960 fast:v65,FROM=.43,PERIOD=.043,KEEP=240,MULT=2 dual:v65,FROM=.56,PERIOD=.09,KEEP=960,MULT=1,REPLACE=1 | tee research/experiments/v65/panel.log
