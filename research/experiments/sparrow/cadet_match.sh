set -eo pipefail
B=bin/sparrow
D=research/experiments/sparrow
g++-16 -std=c++23 -O3 -march=native "$B"/cadet_cf.cpp -o "$B"/cadet_cf
python3 "$D"/cadet_match.py cadetBase
