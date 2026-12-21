set -e
D=research/experiments/v58
python3 $D/test.py
clang++ -O3 -march=native -std=c++23 $D/probe.cpp -o bin/band58
for w in 244 48 850;do
export W=$w
mkdir -p bin/band58_$W
ls bin/cf_local/cases/s1217a/*s00* | xargs -P9 -n1 sh -c 'b=$(basename $0 .in); out=bin/band58_$W/$b; PROBE=bin/cf_local/runs/screen54/${b}_v38_original.out ROUTE_TL=2 bin/band58 < "$0" > $out.out 2>$out.log'
awk -v t=$W '{for(i=1;i<=4;i++)s[i]+=$i;n+=($4>0)}END{print t,s[1],s[2],s[3],s[4],n}' bin/band58_$W/*.log
done
