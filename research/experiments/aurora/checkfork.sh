set -eu
d=research/experiments/aurora
while [ ! -s "$d/fork_evidence.csv" ]; do sleep 3;done
cmp bin/stride/forktip.cpp research/sources/former_names/solver_forktip.cpp
test "$(shasum -a 256 versions/compact/forktip.cpp|cut -d ' ' -f1)" = aed907952721042fd5eebebee1b6b71c3bbeee9f0bd4c65c98c907618406e2f4
clang++ -std=c++23 -march=native -O3 -DMOCK_WIN versions/compact/forktip.cpp -o bin/stride/forktipmock
python3 research/experiments/stride/releasecheck.py forktipmock
python3 $d/four.py forkguard bills 4.0 tip:forktipmock
python3 $d/four.py tip_cliffs cliffs 1.7 tip:forktipmock
python3 $d/four.py tip_density edges2 1.6 tip:forktipmock
bash $d/build.sh forklens aurora fix bill cap continuity fast sundial regret fork deep forkproof
python3 $d/four.py inspecttip dev50 .6 tip:forklens
