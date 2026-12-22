#!/bin/bash
cd /Users/ameya/Downloads/files/research/experiments/915_throughput
S=/private/tmp/claude-501/s/648241982013/scratchpad; f=$1; F=$(ls ../../../bin/cf_local/cases/relay1_fresh/${f}_s00*); b=$(basename $F .in); X=$S/deep64_${b}_x64a.out
for t in .07 .1 .13 .16 .2 .24 .28 .33; do (
 a=$(CTF=$t REF=$X INIT=$X ROUTE_TL=1.1 ./equil < $F); c=$(CTF=$t REF=$X INIT=$S/short_$f.out ROUTE_TL=1.1 ./equil < $F)
 echo "$f from best: $a | from short: ${c#T * }" ) & done; wait
