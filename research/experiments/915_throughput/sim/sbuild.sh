#!/bin/bash
# sbuild.sh VERSION... : build versions/compact/VERSION.cpp unmodified with GCC as on the judge, on the instruction clock
cd /Users/ameya/Downloads/files/research/experiments/915_throughput/sim; mkdir -p bin
for v in "$@"; do ( [ -x bin/$v ] || g++-16 -O2 -std=c++23 -DONLINE_JUDGE -include instr_sim.hpp ../../../../versions/compact/$v.cpp -o bin/$v 2>bin/$v.err || { echo "FAILED $v"; grep -m2 error bin/$v.err; } ) & done; wait
