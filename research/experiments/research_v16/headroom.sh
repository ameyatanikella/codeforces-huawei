#!/bin/bash
cd "$(dirname "$0")"
H=/Users/ameya/Downloads/files/routing/research_v11/dev/hard; P=/Users/ameya/Downloads/files/routing/research_v11/dev/fp
INST="$H/h00a_q2_027.in $H/h05a_q2_049.in $H/h09a_q2_030.in $H/h11a_q2_053.in $P/fa_0.in $P/fb_0.in $P/fc_0.in $P/fd_0.in"
echo "suite,file,seed,solver,tl,points,route" > headroom.csv
python3 runmany.py headroom.csv v15 2.0 1,2,3 6 $INST > headroom.log 2>&1
python3 runmany.py headroom.csv v15 32 1 6 $INST >> headroom.log 2>&1
python3 runmany.py headroom.csv v15 128 1 6 $INST >> headroom.log 2>&1
