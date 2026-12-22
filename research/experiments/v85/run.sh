set -e
D=research/experiments/v85
python3 $D/build.py
clang++ -O3 -march=native -std=c++23 research/sources/former_names/solver_v85.cpp -o bin/v85
for f in bin/cf_local/cases/s1217a/p{03,10,23}_s00*.in;do
 TRACE85=1 ROUTE_TL=1 bin/v85 < "$f" >bin/check85.out
 bin/scorer "$f" bin/check85.out | head -1
done
runfam(){ bash research/experiments/v52/fam.sh "$@"; }
runfam temp85 bin/v85
runfam slow85 bin/v85 "CYCLE=32768 BURST=8192 HOT=1.18 BEGIN=.46"
runfam hot85 bin/v85 "CYCLE=16384 BURST=2048 HOT=1.65 BEGIN=.38"
python3 research/experiments/v52/cmp.py|tail -7
