set -eu
D=research/experiments/meridian
B=bin/meridian
python3 $D/sample.py build & s=$!
g++-16 -std=c++23 -O3 -march=native -Wall $D/fit.cpp -o $B/fit & f=$!
python3 $D/splice.py build & b=$!
python3 $D/race.py build & r=$!
python3 $D/imprint.py build
wait "$b"
wait "$f"
wait "$s"
wait "$r"
