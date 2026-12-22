#!/bin/bash
# one.sh CASEFILE SEEDS "TUNE" ... : mean/max points per setting on one case
F=$1; n=$2; shift 2; S=/private/tmp/claude-501/s/648241982013/scratchpad/one; mkdir -p $S; b=$(basename $F .in)
i=0; for t in "$@"; do i=$((i+1)); for s in $(seq 1 $n); do ( TUNE="$t" ROUTE_TL=${TL:-1.1} ROUTE_RNG=$((s*77+5)) ${BIN:-./tune4_i} < $F > $S/$b.$i.$s; /Users/ameya/Downloads/files/bin/scorer $F $S/$b.$i.$s | awk '/points/{print $2}' > $S/$b.$i.$s.p ) & done; wait
echo "$b [$t] $(cat $S/$b.$i.*.p | awk '{s+=$1; if($1>m)m=$1} END{printf "mean %.4f max %.4f n %d",s/NR,m,NR}')"; done
