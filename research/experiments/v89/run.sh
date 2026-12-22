set -e
D=research/experiments/v89
python3 $D/build.py
clang++ -O3 -march=native -std=c++23 research/sources/former_names/solver_v89.cpp -o bin/v89
runfam(){ bash research/experiments/v52/fam.sh "$@"; }
runfam multi89 bin/v89
runfam fast89 bin/v89 "MODE=1 DEBT=0 PREM=0"
runfam slow89 bin/v89 "MODE=1 RATE=4 DEBT=1 PREM=0"
runfam long89 bin/v89 "RATE=2 DEBT=.25 PREM=.25"
python3 research/experiments/v52/cmp.py|tail -4
