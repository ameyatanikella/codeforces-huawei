set -eu
D=research/experiments/relay
python3 $D/ribbon.py
clang++ -std=c++23 -O3 -march=native -Wall -Wextra research/sources/former_names/solver_ribbon.cpp -o bin/relay/ribbon
PERIODS=1024 LINKS=4 bash $D/check.sh ribbon >$D/ribbon.log 2>&1
python3 $D/bench.py ribbons s03 plain:ribbon,PERIODS=0 two:ribbon,LINKS=2,PERIODS=2048 three:ribbon four:ribbon,LINKS=4,PERIODS=2048
