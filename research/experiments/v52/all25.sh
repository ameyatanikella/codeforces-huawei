#!/bin/bash
# usage: all25.sh TAG "ENV=.." -> research/experiments/v52/all25/TAG.csv (one s00 case per profile, seeds 1-2, TL 2.0)
TAG=$1; ENVS=$2; D=/Users/ameya/Downloads/files; C=$D/bin/cf_local/cases/s1217a; S=$D/bin/scorer; B=$D/bin/v52_dev
O=$D/research/experiments/v52/all25; mkdir -p $O; W=$(mktemp -d)
for f in $(ls $C | grep '_s00_' | sed 's/\.in$//'); do for r in 1 2; do echo "$f $r"; done; done |
 xargs -P6 -n2 sh -c "env $ENVS ROUTE_RNG=\$1 ROUTE_TL=2.0 $B < $C/\$0.in > $W/\$0_\$1.out"
echo "case,seed,points" > $O/$TAG.csv
for o in $W/*.out; do b=$(basename $o .out); f=${b%_*}; r=${b##*_}; echo "$f,$r,$($S $C/$f.in $o | awk '/points/{print $2}')" >> $O/$TAG.csv; done; rm -rf $W
