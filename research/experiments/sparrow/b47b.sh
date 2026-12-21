set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
{ python3 "$D"/juniper_fix.py && bash "$D"/compile.sh juniper; } || exit 1
true
base='dunlin_min dunlin_min:r spinnaker v36d v38_original v38_original:r'
SEED=7770298 python3 "$D"/bench.py juniperRC @"$B"/canyon 2 1.72 $base juniper
SEED=7894193 python3 "$D"/bench.py juniperRL @"$B"/lagoon 2 1.72 $base juniper
python3 "$D"/juniper_audit.py juniperRC juniperRL
"$B"/juniper_fit "$B"/juniperRC/*_juniper.samples -- "$B"/juniperRL/*_juniper.samples > "$B"/juniper_fit.out
grep -q '^eval 1 11 ' "$B"/juniper_fit.out
if [ -e "$D"/juniper.dat ];then cmp "$B"/juniper_fit.out "$D"/juniper.dat;else cp "$B"/juniper_fit.out "$D"/juniper.dat;fi
grep '^eval ' "$D"/juniper.dat
