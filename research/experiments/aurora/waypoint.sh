set -eu
d=research/experiments/aurora
while [ ! -s "$d/baseclock_evidence.csv" ]; do sleep 2;done
test "$(shasum -a 256 versions/compact/waypoint2.cpp|cut -d ' ' -f1)" = d31093b41d014a2e654c1ed875d14bd09e7a40363720c5669c8c358b98fb9341
clang++ -std=c++23 -march=native -O3 -DMOCK_WIN versions/compact/waypoint2.cpp -o bin/stride/waypoint2mock
python3 research/experiments/stride/releasecheck.py waypoint2mock
python3 $d/four.py waypointguard bills 4.0 waypoint:waypoint2mock
