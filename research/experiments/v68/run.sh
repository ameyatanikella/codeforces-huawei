set -e
D=research/experiments/v68
python3 $D/build.py
clang++ -O3 -march=native -std=c++23 $D/coverage.cpp -o bin/cov68 &
clang++ -O3 -march=native -std=c++23 research/sources/former_names/solver_v68.cpp -o bin/v68
wait
for mix in 0 .45 1;do for f in bin/cf_local/cases/s1217a/*s00*;do b=$(basename $f .in);LABEL=bin/cf_local/runs/screen54/${b}_v38_original.out MIX=$mix bin/cov68 < $f;done | awk -v t=$mix '{a+=$1;b+=$2;c+=$3;n+=$4}END{print t,a/n,b/n,c/n}' ;done
python3 research/experiments/v56/panel.py panel68 1 blend:v68 pure:v68,MIX=1,RANK=.6,INC=.9 pool:v68,MIX=.7,RANK=0,INC=0 incoming:v68,MIX=.12,INC=.7,RANK=.05 | tee $D/panel.log
