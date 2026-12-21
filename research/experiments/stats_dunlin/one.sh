#!/bin/bash
# one.sh TAG TL RNG CASE [BIN]
S=/private/tmp/claude-501/s/106029985711/scratchpad; f=$4; b=$(basename $f .in); bin=${5:-$S/bin/dunlin}
ROUTE_TL=$2 ROUTE_RNG=$3 $bin < $f > $S/runs/$1/$b.out 2>/dev/null
p=$(/Users/ameya/Downloads/files/bin/scorer $f $S/runs/$1/$b.out | awk '/points/{print $2}')
echo "$b $p"
