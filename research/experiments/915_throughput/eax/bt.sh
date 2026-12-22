#!/bin/bash
# bt.sh BIN "ENV" case.. : beam runs in parallel, one line per case
B=$1;E=$2;shift 2;C=/Users/ameya/Downloads/files/bin/cf_local/cases;cd /Users/ameya/Downloads/files/research/experiments/915_throughput/eax
for c in "$@";do (b=$(basename $c);t=$(mktemp);env $E ./$B $C/$c.in q1/$b.pop 2>$t.e >$t.o;echo "[$E] $(tail -1 $t.e) | $(/Users/ameya/Downloads/files/bin/scorer $C/$c.in $t.o|grep -E 'points|reason'|tr '\n' ' ')";rm -f $t $t.e $t.o)& done;wait
