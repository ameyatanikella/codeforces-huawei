set -eu
arm=$1
d=research/experiments/aurora
test "$arm" = reef || test "$arm" = cove
cmp "research/sources/former_names/solver_$arm.cpp" "bin/stride/$arm.cpp"
test "$(wc -lc < versions/compact/$arm.cpp|awk '{print $1+$2}')" -le 65536
clang++ -std=c++23 -march=native -O3 -DMOCK_WIN versions/compact/$arm.cpp -o bin/stride/${arm}mock
python3 research/experiments/stride/releasecheck.py ${arm}mock
python3 $d/four.py ${arm}guard bills 4.0 $arm:${arm}mock
python3 $d/four.py ${arm}_cliffs cliffs 1.7 $arm:${arm}mock
python3 $d/four.py ${arm}_density edges2 1.6 $arm:${arm}mock
python3 $d/meridian_limits.py $arm
