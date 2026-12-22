#!/bin/bash
# onecase.sh CASE SEEDS TL bin... : full-length runs of several builds on one case
F=$1; n=$2; TL=$3; shift 3; D=$(mktemp -d /private/tmp/claude-501/s/648241982013/scratchpad/onecase.XXXXXX)
for v in "$@"; do for s in $(seq 1 $n); do echo "$v $s"; done; done | ROUTE_TL=$TL F=$F D=$D xargs -P 10 -L1 sh -c 'ROUTE_RNG=$(($1*7919+13)) ./$0 < "$F" > "$D/$0.$1" 2>/dev/null; /Users/ameya/Downloads/files/bin/scorer "$F" "$D/$0.$1" | awk "/points:/{print \$2}" > "$D/$0.$1.p"'
for v in "$@"; do cat "$D/$v".*.p | awk -v v=$v -v f=$(basename $F) '{a+=$1;b+=$1*$1;n++} END{m=a/n;printf "%s %s mean %.4f se %.4f n %d\n",f,v,m,sqrt((b/n-m*m)/(n-1)),n}'; done
