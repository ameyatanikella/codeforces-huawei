#!/bin/bash
# accept.sh OUTDIR SEEDS bin... : fixed-work probes over several seeds
D=$1; n=$2; shift 2; mkdir -p "$D"
for v in "$@"; do for s in $(seq 1 $n); do echo "$v $s $D"; done; done | xargs -P 10 -L1 sh -c 'ROUTE_RNG=$(($1*7919+13)) ./$0 </dev/null > "$2/$0.$1" 2>/dev/null'
for v in "$@"; do cat "$D/$v".* | awk -v v=$v '/^it/{a+=$4;aa+=$4*$4;n++} /^end/{f+=$5;ff+=$5*$5} END{printf "%s accepted mean %.0f sd %.0f | F mean %.6f sd %.6f n %d\n",v,a/n,sqrt(aa/n-(a/n)^2),f/n,sqrt(ff/n-(f/n)^2),n}'; done
