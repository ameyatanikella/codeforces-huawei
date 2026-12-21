set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
{ python3 "$D"/rowan_safe.py && bash "$D"/compile.sh rowan_safe; } || exit 1; { python3 "$D"/turnstone.py turnstone godwit teal && bash "$D"/compile.sh turnstone turnstone_min godwit godwit_min teal teal_min; } || exit 1
{ python3 "$D"/check.py turnstone && python3 "$D"/check.py godwit && python3 "$D"/check.py teal && python3 "$D"/lexcmp.py turnstone godwit teal; } || exit 1
base='dunlin_min dunlin_min:r spinnaker spinnaker:r v36d v38_original v38_original:r ruff_min loon_min turnstone_min godwit_min teal_min'
SEED=4141866 python3 "$D"/bench.py rowanSafeC @"$B"/canyon 1 1.72 $base rowan_safe
SEED=4274298 python3 "$D"/bench.py rowanSafeL @"$B"/lagoon 1 1.72 $base rowan_safe
python3 "$D"/rowan_audit.py rowanSafeC rowanSafeL
g++-16 -Wall -O3 -march=native -std=c++23 "$D"/rowan_fit.cpp -o "$B"/rowan_fit
"$B"/rowan_fit "$B"/rowanSafeC/*_rowan_safe.samples -- "$B"/rowanSafeL/*_rowan_safe.samples > "$B"/rowan_fit.out
grep -q '^eval 1 11 ' "$B"/rowan_fit.out
if [ -e "$D"/rowan.dat ];then cmp "$B"/rowan_fit.out "$D"/rowan.dat;else cp "$B"/rowan_fit.out "$D"/rowan.dat;fi
grep '^eval ' "$D"/rowan.dat
