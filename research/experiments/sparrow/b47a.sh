set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
{ python3 "$D"/juniper.py && bash "$D"/compile.sh juniper && g++-16 -O3 -Wall -std=c++23 -march=native "$B"/juniper_fit.cpp -o "$B"/juniper_fit; } || exit 1; { python3 "$D"/stilt.py stilt pochard && bash "$D"/compile.sh stilt stilt_min pochard pochard_min; } || exit 1
{ python3 "$D"/check.py stilt && python3 "$D"/check.py pochard && python3 "$D"/lexcmp.py stilt pochard; } || exit 1
base='dunlin_min dunlin_min:r spinnaker v36d v38_original v38_original:r loon_min ruff_min jacana_min turnstone_min godwit_min teal_min eider_min gannet_min stilt_min pochard_min'
SEED=7770298 python3 "$D"/bench.py juniperC @"$B"/canyon 2 1.72 $base juniper
SEED=7894193 python3 "$D"/bench.py juniperL @"$B"/lagoon 2 1.72 $base juniper
python3 "$D"/juniper_audit.py juniperC juniperL
"$B"/juniper_fit "$B"/juniperC/*_juniper.samples -- "$B"/juniperL/*_juniper.samples > "$B"/juniper_fit.out
grep -q '^eval 1 11 ' "$B"/juniper_fit.out
if [ -e "$D"/juniper.dat ];then cmp "$B"/juniper_fit.out "$D"/juniper.dat;else cp "$B"/juniper_fit.out "$D"/juniper.dat;fi
grep '^eval ' "$D"/juniper.dat
