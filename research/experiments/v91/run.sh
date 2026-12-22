set -e
D=research/experiments/v91
python3 $D/build.py
clang++ -O3 -march=native -std=c++23 research/sources/former_names/solver_v91.cpp -o bin/solver_v91
runfam(){ bash research/experiments/v52/fam.sh "$@"; }
runfam ratio91 bin/solver_v91
runfam flex91 bin/solver_v91 "RATIO=0 BAL=.2"
runfam link91 bin/solver_v91 "RATIO=.42 BAL=0"
runfam counter91 bin/solver_v91 "RATIO=-.2 BAL=.08"
python3 research/experiments/v52/cmp.py |tail -4
