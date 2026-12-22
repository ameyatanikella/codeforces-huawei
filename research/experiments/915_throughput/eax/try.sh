#!/bin/bash
# try.sh BIN "ENV" case..  : runs in parallel, prints one line per case with the scorer's verdict
B=$1;E=$2;shift 2;C=/Users/ameya/Downloads/files/bin/cf_local/cases;T=/private/tmp/claude-501/s/648241982013/scratchpad
for c in "$@";do (o=$T/try_$$_$(basename $c);env $E ./$B < $C/$c.in 2>$o.err >$o.out;echo "$(basename $c) [$E] $(tail -1 $o.err) | $(/Users/ameya/Downloads/files/bin/scorer $C/$c.in $o.out|grep -E 'points|reason'|tr '\n' ' ')";rm -f $o.err $o.out)& done;wait
