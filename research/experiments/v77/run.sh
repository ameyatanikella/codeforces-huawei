set -e
python3 research/experiments/v77/build.py
clang++ -O3 -march=native -std=c++23 research/sources/former_names/solver_v77.cpp -o bin/v77
runfam(){ bash research/experiments/v52/fam.sh "$@"; }
runfam graph77 bin/v77
runfam zone77 bin/v77 "GRAPH=0 AMP=0.25"
runfam focus77 bin/v77 "GRAPH=2 AMP=0 SIZE=28"
python3 research/experiments/v52/cmp.py|tail -8
