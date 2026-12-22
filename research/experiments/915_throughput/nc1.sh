#!/bin/bash
cd /Users/ameya/Downloads/files/research/experiments/915_throughput
python3 scale.py nc1x relay2_fresh 01 9 b1:./knob:1.1:1 b2:./knob:1.1:2 n1:./knob:1.1:1::CONF=0 n2:./knob:1.1:2::CONF=0 h1:./knob:1.1:1::CONF=.4 h2:./knob:1.1:2::CONF=.4
python3 cmp.py b1,b2 nc1x.csv
