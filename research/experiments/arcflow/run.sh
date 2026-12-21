set -e
D=research/experiments/arcflow
python3 $D/probe.py
clang++ -O3 -std=c++23 -march=native $D/probe.cpp -o bin/probeThread
for arm in v38_original repeat38 v36d;do
 ls bin/cf_local/cases/s1217a/*s00*.in| xargs -P6 -n1 sh -c 'f=$(basename "$1" .in); a=$(FILE=bin/cf_local/runs/screen90/${f}_'$arm'.out ROUTE_TL=.4 bin/probeThread < "$1") && echo "$f $a"' sh >$D/$arm$TAG.log
 awk '{a+=$2;b+=$3;c+=$4}END{print NR,a,b,c}' $D/$arm$TAG.log
done
