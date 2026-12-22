set -e
D=research/experiments/arcflow
python3 $D/outer.py
clang++ -O3 -std=c++23 -march=native research/sources/former_names/solver_timeflow.cpp -o bin/timeflow
PANEL=s02 python3 $D/matched.py flow25 static:arcflow,AMP=1.7 full:timeflow,AMP=1.7 flow:timeflow,AMP=.7 init:timeflow,GUIDE=1
