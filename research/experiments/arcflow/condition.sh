set -e
D=research/experiments/arcflow
python3 $D/condition.py
clang++ -march=native -std=c++23 -O3 research/sources/former_names/solver_conditional.cpp -o bin/conditional
PANEL=s00 python3 $D/matched.py cond25 simple:conditional direction:conditional,OFFSET=0 mass:conditional,ORIENT=0,OFFSET=1.2 channel:checkchannel/release
