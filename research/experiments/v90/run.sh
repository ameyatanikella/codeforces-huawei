set -e
D=research/experiments/v90
python3 $D/build.py
clang++ -O3 -march=native -std=c++23 research/sources/former_names/solver_v90.cpp -o bin/v90
runfam(){ bash research/experiments/v52/fam.sh "$@"; }
runfam dynamic90 bin/v90 "PERIOD=32768 DIV=.24 DRIFT=.6"
runfam fresh90 bin/v90 "DIV=.08 CEIL=131072 PERIOD=16384 DRIFT=.5"
runfam stable90 bin/v90 "DIV=.40 CEIL=524288 PERIOD=65536 DRIFT=.4"
runfam decay90 bin/v90 "DIV=.5 CEIL=262144 PERIOD=65536 DRIFT=.98"
python3 research/experiments/v52/cmp.py |tail -4
