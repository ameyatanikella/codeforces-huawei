#!/bin/bash
# checkrel.sh BIN file.in .. : full-length runs, 6 at a time; valid?, points, time, peak memory
B=$1;shift;T=/private/tmp/claude-501/s/648241982013/scratchpad
one(){ B=$1;f=$2;T=$3;o=$T/ck_$$_$(basename $f);/usr/bin/time -l $B < $f > $o.out 2> $o.t;echo "$(basename $f .in) $(/Users/ameya/Downloads/files/bin/scorer $f $o.out|grep -E 'valid|points|reason'|tr '\n' ' ') $(awk '/real/{printf "wall %s cpu %s ",$1,$3+$5} /maximum resident/{printf "%.0fMB",$1/1048576}' $o.t)";rm -f $o.out $o.t; }
export -f one;printf '%s\n' "$@"|xargs -P 6 -I{} bash -c "one $B {} $T"
