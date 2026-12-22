set -eu
name=$1
shift
test ! -e "versions/compact/$name.cpp"
test ! -e "research/sources/former_names/solver_$name.cpp"
python3 research/experiments/aurora/lab.py "${name}source" "$@"
cp "bin/stride/${name}source.cpp" "research/sources/former_names/solver_$name.cpp"
GOAL=64980 python3 research/experiments/v36/packseq.py "research/sources/former_names/solver_$name.cpp" "versions/compact/$name.cpp"
wc -lc "versions/compact/$name.cpp"
shasum -a 256 "versions/compact/$name.cpp"
clang++ -std=c++23 -O3 -march=native "versions/compact/$name.cpp" -o "bin/stride/${name}p"
python3 research/experiments/stride/releasecheck.py "${name}p"
