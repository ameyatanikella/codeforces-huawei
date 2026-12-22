set -e
D=research/experiments/v88
python3 $D/build.py
clang++ -O3 -march=native -std=c++23 research/sources/former_names/solver_v88.cpp -o bin/v88
runfam(){ bash research/experiments/v52/fam.sh "$@"; }
runfam archive88 bin/v88
runfam dense88 bin/v88 "STEP=2048 DEPTH=4 POL=1"
runfam slow88 bin/v88 "STEP=65536 DEPTH=10 POL=1 OLD=3"
runfam skip88 bin/v88 "STEP=8192 DEPTH=3 POL=2 OLD=5"
python3 research/experiments/v52/cmp.py |tail -4
