set -e
python3 research/experiments/v78/build.py
clang++ -O3 -march=native -std=c++23 research/sources/former_names/solver_v78.cpp -o bin/v78
runfam(){ bash research/experiments/v52/fam.sh "$@"; }
runfam fee78 bin/v78
runfam far78 bin/v78 "FEE=16 CAP=72"
runfam near78 bin/v78 "FEE=1 CAP=12"
python3 research/experiments/v52/cmp.py|tail -11
