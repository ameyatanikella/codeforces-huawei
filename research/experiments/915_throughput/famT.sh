#!/bin/bash
cd /Users/ameya/Downloads/files/research/experiments/915_throughput
A=(); for s in 1 2; do for k in .5 .7 1 1.4 2; do A+=("f${k}_$s:./knob:1.1:$s::FAC=$k:TZ=1"); done; done
python3 scale.py famT relay3_fresh 0123 9 "${A[@]}"
