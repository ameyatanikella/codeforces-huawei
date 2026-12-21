#!/bin/sh
# usage: iters.sh BIN [ARM] -> main-anneal iterations per instance (median of 3), TL 1.2
B=$1; A=${2:-0}
for f in dev/hard/h00a_q2_027.in dev/hard/h05a_q2_049.in dev/fp/fa_0.in dev/varied/v05_500.in dev/mixed/rand_300.in dev/varied/v17_500.in; do
  r=""; for i in 1 2 3; do r="$r $(ARM=$A ROUTE_TL=1.2 ROUTE_VERBOSE=1 $B < $f 2>&1 >/dev/null | grep -m1 'anneal:' | sed 's/.*iters=\([0-9]*\).*/\1/')"; done
  echo "$f $(echo $r | tr ' ' '\n' | sort -n | sed -n 2p) [$r ]"
done
