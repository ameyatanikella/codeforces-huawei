#!/bin/bash
# lineprof.sh BIN CASE : which source lines the time goes to (several short samples of one long run)
S=/private/tmp/claude-501/s/648241982013/scratchpad; export ROUTE_TL=8; ./$1 < $2 > /dev/null & P=$!; sleep .8
for i in 1 2 3 4 5 6; do sample $P 1 1 -mayDie -file $S/lp$i.txt >/dev/null 2>&1; done; kill $P 2>/dev/null; wait 2>/dev/null
