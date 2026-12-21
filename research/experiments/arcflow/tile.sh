set -eu
D=research/experiments/arcflow
python3 $D/tile.py
clang++ -std=c++23 -march=native -O3 $D/tile.cpp -o bin/tiles
for arm in v38_original repeat38 v36d;do
 ls bin/cf_local/cases/s1217a/*s00*.in| xargs -P6 -n1 sh -c 'f=$(basename "$1" .in); a=$(FILE=bin/cf_local/runs/screen90/${f}_'$arm'.out ROUTE_TL=.65 bin/tiles < "$1") && echo "$f $a"' sh >$D/tiles_$arm.log
 awk '{a+=$2;b+=$3;c+=$4;d+=$5;t+=$6}END{print NR,a,b,c,d,t/NR}' $D/tiles_$arm.log
done
