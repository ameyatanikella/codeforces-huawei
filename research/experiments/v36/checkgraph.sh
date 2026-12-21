set -eu
python3 builder.py checkgraph
g++ -O3 -march=native -std=c++20 -I. "$D/checkgraph.cpp" -o "$D/checkgraph"
python3 checkgraphrun.py
