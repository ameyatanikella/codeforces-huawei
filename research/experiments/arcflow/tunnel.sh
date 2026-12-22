set -eu
D=research/experiments/arcflow
python3 $D/tunnel.py
clang++ -std=c++23 -march=native -O3 research/sources/former_names/solver_tunnel.cpp -o bin/tunnel
python3 $D/matched.py tunnelWide loss:tunnel symmetric:tunnel,CEIL=.15,FLOOR=.18 gain:tunnel,FLOOR=2,CEIL=.08,FIN=.58 sharpen:tunnel,FLOOR=.25,CEIL=.25,BEND=-.46
