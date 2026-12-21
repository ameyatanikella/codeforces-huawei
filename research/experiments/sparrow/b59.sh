set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
{ python3 "$D"/pitta.py pitta potoo bushtit && bash "$D"/compile.sh pitta pitta_min potoo potoo_min bushtit bushtit_min; } || exit 1
{ python3 "$D"/check.py pitta && python3 "$D"/check.py potoo && python3 "$D"/check.py bushtit && python3 "$D"/lexcmp.py pitta potoo bushtit; } || exit 1
base='kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min dunlin_min:r falcon_min pitta_min potoo_min bushtit_min thrush_min jay_min bittern_min gull_min barbet_min munia_min manakin_min lorikeet_min jacamar_min whimbrel_min swan_min goldcrest_min ibisbill_min spoonbill_min hawfinch_min waxwing_min tinamou_min auklet_min'
bash "$D"/marina_probe.sh > "$B"/marina_probe.log 2>&1 || { tail -15 "$B"/marina_probe.log; echo "check marina"; }
bash "$D"/pendulum_probe.sh > "$B"/pendulum_probe.log 2>&1 || { tail -16 "$B"/pendulum_probe.log; echo "check pendulum"; }
python3 "$D"/isowork.py
names="$(cat "$B"/equal_arms.txt)"
study="kagu_min spoonbill_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min dunlin_min:r falcon_min pitta_min potoo_min bushtit_min $names"
SEED=7109947 python3 "$D"/bench.py equalL @"$B"/lagoon 2 1.89 $study
python3 "$D"/equal_results.py L
SEED=7092814 python3 "$D"/bench.py equalM @"$B"/mesa 2 1.89 $study
python3 "$D"/equal_results.py L M | tee "$D"/equal63.txt
