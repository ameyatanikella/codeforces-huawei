set -e
D=research/experiments/v57
python3 $D/probe.py
clang++ -O3 -march=native -std=c++23 $D/probe.cpp -o bin/pool57
for k in 6 8 10;do for m in 1 2 3;do
export K=$k MODE=$m
mkdir -p bin/pool57_$k$m
ls bin/cf_local/cases/s1217a/*s00* | xargs -P9 -n1 sh -c 'b=$(basename $0 .in); out=bin/pool57_$K$MODE/$b; PROBE=bin/cf_local/runs/screen54/${b}_v38_original.out ROUTE_TL=.55 bin/pool57 < "$0" > $out.out 2>$out.log'
awk -v t=$k$m '{s+=$1;n+=($1>0)}END{print t,s,n}' bin/pool57_$k$m/*.log
done;done
