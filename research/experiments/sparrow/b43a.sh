set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
python3 "$D"/rowan.py
bash "$D"/compile.sh rowan
base='dunlin_min dunlin_min:r spinnaker spinnaker:r v36d v38_original v38_original:r ruff_min loon_min'
SEED=4141866 python3 "$D"/bench.py rowanC @"$B"/canyon 1 1.72 $base rowan
SEED=4274298 python3 "$D"/bench.py rowanL @"$B"/lagoon 1 1.72 $base rowan
python3 "$D"/rowan_audit.py rowanC rowanL
g++-16 -Wall -O3 -march=native -std=c++23 "$D"/rowan_fit.cpp -o "$B"/rowan_fit
"$B"/rowan_fit "$B"/rowanC/*_rowan.samples -- "$B"/rowanL/*_rowan.samples > "$B"/rowan_fit.out
grep -q '^eval 1 11 ' "$B"/rowan_fit.out
if [ -e "$D"/rowan.dat ];then cmp "$B"/rowan_fit.out "$D"/rowan.dat;else cp "$B"/rowan_fit.out "$D"/rowan.dat;fi
grep '^eval ' "$D"/rowan.dat
