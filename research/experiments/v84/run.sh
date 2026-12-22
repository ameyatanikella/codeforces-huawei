set -e
D=research/experiments/v84
python3 $D/build.py
clang++ -O3 -march=native -std=c++23 research/sources/former_names/solver_v84.cpp -o bin/v84
runfam(){ bash research/experiments/v52/fam.sh "$@"; }
runfam live84 bin/v84
runfam dual84 bin/v84 "PRIOR=.82 LEARN=0"
runfam slow84 bin/v84 "LEARN=.43 EW=.01"
runfam mix84 bin/v84 "LEARN=.55 EW=.18 PRIOR=.45"
python3 research/experiments/v52/cmp.py|tail -4
