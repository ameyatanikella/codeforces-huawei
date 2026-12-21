set -eu
export VARIANT=$1
name=$2
test ! -e "versions/$name.cpp"
test ! -e "research/sources/solver_$name.cpp"
python3 research/experiments/stride/lab.py "${name}src" direction_release
cp "bin/stride/${name}src.cpp" "research/sources/solver_$name.cpp"
GOAL=64980 python3 research/experiments/v36/packseq.py "research/sources/solver_$name.cpp" "versions/$name.cpp"
wc -lc "versions/$name.cpp"
shasum -a 256 "versions/$name.cpp"
clang++ -std=c++23 -O3 -march=native "versions/$name.cpp" -o "bin/stride/${name}p"
