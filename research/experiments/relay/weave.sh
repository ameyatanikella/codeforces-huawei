set -eu
D=research/experiments/relay
python3 $D/weave.py
clang++ -std=c++23 -O3 -march=native -Wall -Wextra research/sources/former_names/solver_weave.cpp -o bin/relay/weave
CADENCE=256 SPANMAX=256 bash $D/check.sh weave >$D/weave.log 2>&1
python3 $D/bench.py weave1 wide plain:weave,CADENCE=0 short:weave,SPANMAX=56,CADENCE=512 cold:weave,PERTURB=0 mixed:weave long:weave,SPANMAX=192,CADENCE=4096,PERTURB=.75
python3 $D/report.py weave1 wide
