set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
{ python3 "$D"/redshank.py redshank petronia sunbittern && bash "$D"/compile.sh redshank redshank_min petronia petronia_min sunbittern sunbittern_min; } || exit 1
{ python3 "$D"/check.py redshank && python3 "$D"/check.py petronia && python3 "$D"/check.py sunbittern && python3 "$D"/lexcmp.py redshank petronia sunbittern; } || exit 1
base='kagu_min spoonbill_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min dunlin_min:r falcon_min redshank_min petronia_min sunbittern_min waxwing_min tinamou_min auklet_min pitta_min potoo_min bushtit_min fulvetta_min pintail_min roller_min seriema_min grosbeak_min fantail_min courser_min sunbird_min kinglet_min palmchat_min gallinule_min sapsucker_min woodlark_min reedling_min goldeneye_min'
study='redshank_min petronia_min sunbittern_min kagu_min spoonbill_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min dunlin_min:r falcon_min reservoir:0 reservoir:1 reservoir:2 reservoir:4 reservoir:8 reservoir:16 reservoir:32 reservoir:64 reservoir:128 reservoir:256 reservoir:512 reservoir:1024 reservoir:74 reservoir:148 reservoir:264 reservoir:520 reservoir:136 reservoir:1028'
SEED=9482561 python3 "$D"/bench.py reservoirH @"$B"/heath 2 1.89 $study
SEED=5569195 python3 "$D"/bench.py reservoirV @"$B"/vale 2 1.89 $study
python3 "$D"/reservoir_results.py reservoirH reservoirV|tee "$D"/reservoir50.txt
SEED=6519345 python3 "$D"/bench.py reservoirF @"$B"/fjord 0 1.89 $study
SEED=2548113 python3 "$D"/bench.py reservoirM @"$B"/mesa 1 1.89 $study
python3 "$D"/reservoir_results.py reservoirH reservoirV reservoirF reservoirM|tee "$D"/reservoir100.txt
