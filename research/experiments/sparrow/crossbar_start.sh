set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
g++-16 -std=c++23 -O3 -march=native "$B"/crossbar_oracle.cpp -o "$B"/crossbar_oracle &
oracle_build=$!
bash "$D"/compile.sh crossbar
wait "$oracle_build"
"$B"/crossbar_oracle
python3 "$D"/crossbar_pilot.py
