#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
export D="$(cd ../../.. && pwd)/bin/v36_study" S=../../sources/former_names/solver_v27b.cpp
source low_power_check.sh
export WORKERS=${WORKERS:-4}
unset ROUTE_TL ROUTE_RNG
bash build.sh dpost37 determinant37
for flags in '-O3 -march=native' '-O1 -fsanitize=address,undefined -fno-sanitize-recover=all';do
 g++ -std=c++20 $flags -iquote "$D" ../v37/check_groups.cpp -o "$D/checkgroups37"
 "$D/checkgroups37"
done
python3 dcase37.py det37check vault1 .015 determinant37:REWARD=0 determinant37:FEATURE=3
if [[ "${1:-}" != first ]];then exit 0;fi
opts=(REWARD=0 FEATURE=0 FEATURE=1 FEATURE=2 FEATURE=3 FEATURE=4 FEATURE=5 FEATURE=6 FEATURE=6:HISTORY=15 FEATURE=2:REWARD=.18 FEATURE=3:REWARD=.17 FEATURE=3:REWARD=.045:NOISE=.012)
python3 dcase37.py det37first vault1 .325 "${opts[@]/#/determinant37:}"
