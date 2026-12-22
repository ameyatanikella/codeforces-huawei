#!/bin/bash
# gbuild.sh NAME... : build NAME.cpp the way the judge does (GCC, -O2, C++23), with the instruction clock, as g_NAME
cd /Users/ameya/Downloads/files/research/experiments/915_throughput
one(){ python3 instr_clock.py $1.cpp g_$1.cpp && g++-16 -O2 -std=c++23 -Wall g_$1.cpp -o g_$1 2>g_$1.err && echo "built g_$1 with GCC" || { echo "FAILED $1"; grep -m3 error g_$1.err; }; }
for x in "$@"; do one $x & done; wait
