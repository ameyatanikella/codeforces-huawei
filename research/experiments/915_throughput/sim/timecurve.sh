#!/bin/bash
# timecurve.sh CASE SEEDS : Crowd's score at 1/4, 1/2, 1, 2, 4 times a judge run
F=$1; n=$2; D=$(mktemp -d /private/tmp/claude-501/s/648241982013/scratchpad/tc.XXXXXX)
for m in 0.25 0.5 1 2 4; do for s in $(seq 1 $n); do echo "$m $s"; done; done | F=$F D=$D xargs -P 6 -L1 sh -c 'SIMRATE=$(python3 -c "print(5.3e9*$0)") ROUTE_RNG=$(($1*7919+13)) ./bin/memo915crowd < "$F" > "$D/$0.$1" 2>/dev/null; /Users/ameya/Downloads/files/bin/scorer "$F" "$D/$0.$1" | awk "/points:/{print \$2}" > "$D/$0.$1.p"'
for m in 0.25 0.5 1 2 4; do cat $D/$m.*.p | awk -v m=$m '{a+=$1;b+=$1*$1;n++} END{x=a/n;printf "%sx %.4f±%.4f  ",m,x,sqrt((b/n-x*x)/(n-1))}'; done; echo
