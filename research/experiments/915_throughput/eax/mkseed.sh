#!/bin/bash
# mkseed.sh "ENV" case.. : beam routes into seed/
E=$1;shift;C=/Users/ameya/Downloads/files/bin/cf_local/cases;cd /Users/ameya/Downloads/files/research/experiments/915_throughput/eax
for c in "$@";do (b=$(basename $c);env $E ./fb $C/$c.in /dev/null > seed/$b.r 2> seed/$b.e;tail -1 seed/$b.e|cut -c1-90)& done;wait
