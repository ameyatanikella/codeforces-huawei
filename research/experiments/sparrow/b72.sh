set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
{ python3 "$D"/foundry.py fulvetta pintail roller && bash "$D"/compile.sh fulvetta fulvetta_min pintail pintail_min roller roller_min; } || exit 1
{ python3 "$D"/check.py fulvetta && python3 "$D"/check.py pintail && python3 "$D"/check.py roller && python3 "$D"/lexcmp.py fulvetta pintail roller; } || exit 1
base='kagu_min spoonbill_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min dunlin_min:r falcon_min fulvetta_min pintail_min roller_min waxwing_min tinamou_min auklet_min pitta_min potoo_min bushtit_min'
study='fulvetta_min pintail_min roller_min kagu_min spoonbill_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min dunlin_min:r falcon_min fulvetta_min@1.934 pintail_min@1.934 roller_min@1.934 kagu_min@1.934'
names='kagu_min,dunlin_min,v38_original,v36d,spinnaker,spoonbill_min,falcon_min,fulvetta_min,pintail_min,roller_min'
SEED=7741905 python3 "$D"/bench.py foundryA @"$B"/alpine 1 1.89 $study
SEED=7938827 python3 "$D"/bench.py foundryW @"$B"/willow 1 1.89 $study
python3 "$D"/release_pairs.py "$names" foundryA foundryW|tee "$D"/foundry50.txt
bash "$D"/band_probe.sh > "$B"/band_probe.log 2>&1 || { tail -16 "$B"/band_probe.log; echo "check band"; }
bash "$D"/ripple_probe.sh > "$B"/ripple_probe.log 2>&1 || { tail -14 "$B"/ripple_probe.log; echo "check ripple"; }
bash "$D"/hollow_probe.sh > "$B"/hollow_probe.log 2>&1 || { tail -16 "$B"/hollow_probe.log; echo "check hollow"; }
bash "$D"/grove_probe.sh > "$B"/grove_probe.log 2>&1 || { tail -16 "$B"/grove_probe.log; echo "check grove"; }
SEED=2411738 python3 "$D"/bench.py foundryC @"$B"/canyon 1 1.89 $study
SEED=1854911 python3 "$D"/bench.py foundryH @"$B"/heath 2 1.89 $study
python3 "$D"/release_pairs.py "$names" foundryA foundryW foundryC foundryH|tee "$D"/foundry100.txt
