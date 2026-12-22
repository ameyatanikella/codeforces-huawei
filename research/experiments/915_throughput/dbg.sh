#!/bin/bash
# dbg.sh NAME CASE : line-level profile of NAME.cpp (instruction-clock build, GCC -O2 as on the judge)
cd /Users/ameya/Downloads/files/research/experiments/915_throughput; S=/private/tmp/claude-501/s/648241982013/scratchpad
python3 instr_clock.py $1.cpp g_$1.cpp && g++-16 -O2 -g -std=c++23 -c g_$1.cpp -o $S/$1.o && g++-16 $S/$1.o -o g_$1_dbg && dsymutil g_$1_dbg -o g_$1_dbg.dSYM 2>/dev/null
./lineprof.sh g_$1_dbg $2; python3 lineprof.py g_$1.cpp $S/lp[1-6].txt
