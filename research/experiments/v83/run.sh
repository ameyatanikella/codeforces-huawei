set -e
D=research/experiments/v83
python3 $D/build.py
clang++ -O3 -march=native -std=c++23 research/sources/former_names/solver_v83.cpp -o bin/v83
runfam(){ bash research/experiments/v52/fam.sh "$@"; }
runfam bank83 bin/v83
runfam long83 bin/v83 "SPAN=256 PART=.95 ON=.44"
runfam short83 bin/v83 "SPAN=32 PART=.35 ON=.12"
python3 research/experiments/v52/cmp.py|tail -9
