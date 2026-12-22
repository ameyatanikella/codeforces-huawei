set -eu
d=research/experiments/aurora
while [ ! -s "$d/level_evidence.csv" ];do sleep 3;done
cmp bin/stride/earlyroot.cpp research/sources/former_names/solver_earlyroot.cpp
test "$(shasum -a 256 versions/compact/earlyroot.cpp|cut -d ' ' -f1)" = d312bb5e84d7be360391e51d81610e16ba6fa1448097194f75a13b94d01126f4
clang++ -std=c++23 -march=native -O3 -DMOCK_WIN versions/compact/earlyroot.cpp -o bin/stride/earlyrootmock
python3 research/experiments/stride/releasecheck.py earlyrootmock
WORKERS=8 python3 $d/four.py earlyguard bills 4.0 early:earlyrootmock
WORKERS=8 python3 $d/four.py early_cliffs cliffs 1.7 early:earlyrootmock
WORKERS=8 python3 $d/four.py early_density edges2 1.6 early:earlyrootmock
