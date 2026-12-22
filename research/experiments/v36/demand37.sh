#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
export D="$(cd ../../.. && pwd)/bin/v36_study" S=../../sources/former_names/solver_v27b.cpp
source low_power_check.sh
export WORKERS=${WORKERS:-5}
unset ROUTE_TL ROUTE_RNG
bash build.sh dpost37 dforce37
for flags in '-O3 -march=native' '-O1 -fsanitize=address,undefined -fno-sanitize-recover=all';do
 g++ -std=c++20 $flags -iquote "$D" ../v37/check_demand.cpp -o "$D/checkdemand37"
 "$D/checkdemand37"
done
opts=(DUECOUNT=0:TIGHTEN=0 DUECOUNT=0 DUECOUNT=2 DUECOUNT=5 DUECOUNT=16 DUECOUNT=128 DUECOUNT=7:TIGHTEN=0 DUECOUNT=7:DUEADD=1 DUECOUNT=7:DUEADD=4 DUECOUNT=15:DUEADD=8)
python3 dcase37.py demand37first vault1 .325 "${opts[@]/#/dforce37:}"
