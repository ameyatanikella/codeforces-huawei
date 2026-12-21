set -eu
D=research/experiments/launch
for k;do
 python3 "$D/gen.py" "$k"
 clang++ -O3 -march=native -std=c++23 "bin/launch/$k.cpp" -o "bin/launch/$k"
done
