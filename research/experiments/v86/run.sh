set -e
D=research/experiments/v86
python3 $D/build.py
clang++ -O3 -march=native -std=c++23 research/sources/former_names/solver_v86.cpp -o bin/v86
for f in bin/cf_local/cases/s1217a/p{03,05,10,23}_s00*.in;do
 CHECK86=1 FREQ=32 ROUTE_TL=.8 bin/v86 < "$f" >bin/check86.out
 bin/scorer "$f" bin/check86.out | head -1
done
runfam(){ bash research/experiments/v52/fam.sh "$@"; }
runfam meet86 bin/v86
runfam wide86 bin/v86 "FREQ=512 COUNT=7 SPAN=8"
runfam fast86 bin/v86 "FREQ=64 COUNT=3 SPAN=3"
python3 research/experiments/v52/cmp.py|tail -3
