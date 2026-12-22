#!/bin/bash
cd /Users/ameya/Downloads/files/research/experiments/915_throughput
E=1.6e11; A=()
for s in 1 2; do
 A+=("b$s:./knob:1.1:$s:$E" "hot$s:./knob:1.1:$s:$E:FAC=2:AMAX=2:TZ=2" "vhot$s:./knob:1.1:$s:$E:FAC=5:AMAX=3:TZ=4" "soft$s:./knob:1.1:$s:$E:PRS=.4" "fade$s:./knob:1.1:$s:$E:FADE=.4" "nc$s:./knob:1.1:$s:$E:CONF=0")
done
python3 scale2.py knob8 ./hard6 0 9 "${A[@]}"
python3 cmp.py b1,b2 knob8.csv
