#!/bin/bash
# mkseed.sh "ENV" case.. : beam routes into seed10/
E=$1;shift;C=/Users/ameya/Downloads/files/bin/cf_local/cases;cd /Users/ameya/Downloads/files/research/experiments/915_throughput/eax
for c in "$@";do (b=$(basename $c);env $E ./fb $C/$c.in /dev/null > seed10/$b.r 2> seed10/$b.e;tail -1 seed10/$b.e|cut -c1-90)& done;wait
