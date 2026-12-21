set -eu
D=research/experiments/quarry
python3 $D/make.py capture
python3 $D/meter.py
clang++ -std=c++23 -O3 -march=native $D/audit.cpp -o bin/quarry/audit
bash $D/run.sh early s01 raw:audit fixed:audit,FILM=2 peak:audit,FILM=1,BEGIN=.58 late:audit,BEGIN=.65
