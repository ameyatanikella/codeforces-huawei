#!/bin/bash
set -eu
cd "$(dirname "$0")"
source low_power_check.sh
export WORKERS=${WORKERS:-4}
unset ROUTE_TL ROUTE_RNG
bash build.sh dpost37 dguide37
for flags in '-O3 -march=native' '-O1 -fsanitize=address,undefined -fno-sanitize-recover=all';do
 g++ -std=c++20 $flags -iquote "$D" ../v37/checksuffix.cpp -o "$D/checksuffix37"
 "$D/checksuffix37"
done
python3 dcase37.py valid37 vault1 .015 dguide37:GUIDE=0 dguide37:GUIDE=.42
case "$1" in
 first)
 opts=(GUIDE=0 GUIDE=.28 GUIDE=.66 GUIDE=1 GUIDE=-.55 GUIDE=.65:PRICEPASS=0 GUIDE=.65:PRICEPASS=5 GUIDE=.68:TOP=0 GUIDE=.71:TOP=13 GUIDE=.5:WIDTH=150 GUIDE=.5:FEE=.08 GUIDE=.4:CUTMAX=.22);;
 *)exit 0;;esac
python3 dcase37.py suffix37first vault1 .325 "${opts[@]/#/dguide37:}"
