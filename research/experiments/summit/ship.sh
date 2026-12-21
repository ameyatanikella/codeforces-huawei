set -eu
name=$1
shift
test ! -e "versions/$name.cpp"
test ! -e "research/sources/solver_$name.cpp"
python3 research/experiments/summit/lab.py "${name}source" "$@"
cp "bin/stride/${name}source.cpp" "research/sources/solver_$name.cpp"
GOAL=64980 python3 research/experiments/v36/packseq.py "research/sources/solver_$name.cpp" "versions/$name.cpp"
wc -lc "versions/$name.cpp"
shasum -a 256 "versions/$name.cpp"
clang++ -std=c++23 -O3 -march=native "versions/$name.cpp" -o "bin/stride/${name}p"
python3 research/experiments/stride/releasecheck.py "${name}p"
