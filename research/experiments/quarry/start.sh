set -eu
D=research/experiments/quarry
B=bin/quarry
build(){
 clang++ -std=c++23 -march=native -O3 "$1" -o "$B/$2"
}
build versions/compact/v38_original.cpp v38 &
p1=$!
build versions/compact/v36d.cpp v36d &
p2=$!
build $D/original.cpp v36c &
p3=$!
build versions/compact/v36c.cpp exact
wait "$p1";wait "$p2";wait "$p3"
python3 "$D/bench.py" reference s00 compact:exact
