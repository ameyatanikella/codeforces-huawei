#!/bin/bash
# run.sh TAG TL RNG BIN case...
S=/private/tmp/claude-501/s/106029985711/scratchpad; tag=$1; tl=$2; rng=$3; bin=$4; shift 4
mkdir -p $S/runs/$tag
printf '%s\n' "$@" | xargs -P 9 -I@ $S/one.sh $tag $tl $rng @ $bin | sort > $S/runs/$tag/scores.txt
