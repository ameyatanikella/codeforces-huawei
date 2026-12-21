set -eu
D=research/experiments/meridian
B=bin/meridian
python3 $D/sample.py build & s=$!
g++-16 -std=c++23 -O3 -march=native -Wall $D/fit.cpp -o $B/fit & f=$!
python3 $D/splice.py build
wait "$f"
wait "$s"
python3 $D/race.py build & r=$!
python3 $D/imprint.py build
wait "$r"
