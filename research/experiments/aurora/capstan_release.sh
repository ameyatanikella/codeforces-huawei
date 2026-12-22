set -eu
d=research/experiments/aurora
test "$(shasum -a 256 versions/compact/capstan2.cpp|cut -d ' ' -f1)" = 2c9d3c81eea414c90ed811b9744e67f0a0664d2343ed6b1919baa76c789f8d3c
cmp bin/stride/capstan2.cpp research/sources/former_names/solver_capstan2.cpp
clang++ -std=c++23 -march=native -O3 -DMOCK_WIN versions/compact/capstan2.cpp -o bin/stride/capstan2mock
python3 research/experiments/stride/releasecheck.py capstan2mock
python3 $d/four.py capstanguard bills 4.0 capstan:capstan2mock
python3 $d/four.py capstan_cliffs cliffs 1.7 capstan:capstan2mock
python3 $d/four.py capstan_density edges2 1.6 capstan:capstan2mock
