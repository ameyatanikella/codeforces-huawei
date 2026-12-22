#!/bin/bash
# mkseed5.sh DIR "ENV" WORKERS case.. : routes of the fast beam into DIR/
D=$1;E=$2;W=$3;shift 3;C=/Users/ameya/Downloads/files/bin/cf_local/cases;cd /Users/ameya/Downloads/files/research/experiments/915_throughput/eax;mkdir -p $D
printf '%s\n' "$@"|xargs -P $W -I{} bash -c 'b=$(basename {});env '"$E"' ./${BIN:-fb5} '$C'/{}.in /dev/null > '$D'/$b.r 2> '$D'/$b.e'
