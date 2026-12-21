set -eo pipefail
B=bin/sparrow
D=research/experiments/sparrow
python3 "$D"/meter3.py
g++-16 -std=c++23 -march=native -O3 "$B"/meter3_min.cpp -o "$B"/meter3_min
python3 "$D"/lexcmp.py meter3
for p in 0 1 2 3 4;do
 echo "$p" | ROUTE_TL=.31 "$B"/meter3_min |grep ' ok 1'
done
