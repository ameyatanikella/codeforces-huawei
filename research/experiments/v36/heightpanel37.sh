#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
source low_power_check.sh
export WORKERS=${WORKERS:-6}
unset ROUTE_TL ROUTE_RNG
bash build.sh dpost37 dheight37
for flags in '-O3 -march=native' '-O1 -fsanitize=address,undefined -fno-sanitize-recover=all';do
 g++ -std=c++20 $flags -iquote "$D" ../v37/checkheight.cpp -o "$D/checkheight37"
 "$D/checkheight37"
done
opts=(CROSSMAX=127:FILL=0:CROSSPAY=0 CROSSMAX=127:CROSSPAY=0 CROSSMAX=2:CROSSPAY=0 CROSSMAX=4:CROSSPAY=0 CROSSMAX=4:CROSSPAY=.4 CROSSMAX=8:CROSSPAY=.4 CROSSMAX=127:CROSSPAY=.75 CROSSMAX=127:CROSSPAY=-.5 CROSSMAX=6:CROSSPAY=.6:FEE=.08 CROSSMAX=3:CROSSPAY=.5:FILL=0 CROSSMAX=4:WIDTH=350:DEG=12 CROSSMAX=6:WIDTH=160:CROSSPAY=.28)
python3 dcase37.py height37first vault1 .325 "${opts[@]/#/dheight37:}"
python3 frozen37.py
