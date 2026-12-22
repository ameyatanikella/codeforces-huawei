set -e
D=research/experiments/v82
python3 $D/build.py
clang++ -O3 -march=native -std=c++23 research/sources/former_names/solver_v82.cpp -o bin/v82
for f in bin/cf_local/cases/s1217a/p{03,05,10,23}_s00*.in;do
 CHECK82=1 ROUTE_TL=.5 bin/v82 < "$f" >bin/check82.out
 bin/scorer "$f" bin/check82.out |head -1
done
runfam(){ bash research/experiments/v52/fam.sh "$@"; }
runfam ref82 bin/ctl56_v38_original
runfam ctrl82 bin/ctl56_v36d
runfam local82 bin/v82
runfam far82 bin/v82 "FREQ=32768 SPACE=260 JIT=.25"
runfam fast82 bin/v82 "FREQ=2048 SPACE=46 JIT=1.2"
runfam ref82b bin/ctl56_v38_original
python3 research/experiments/v52/cmp.py|tail -6
