set -eu
d=research/experiments/aurora
while [ ! -s "$d/clock_evidence.csv" ];do sleep 2;done
python3 $d/clockstats.py
bash $d/ship.sh sundial2 aurora fix bill cap continuity fast sundial
cmp research/sources/former_names/solver_sundial2.cpp bin/stride/sundial2.cpp
clang++ -std=c++23 -march=native -O3 -DMOCK_WIN versions/compact/sundial2.cpp -o bin/stride/sundial2mock
python3 $d/four.py sundialguard bills 4.0 sundial:sundial2mock
