set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
{ python3 "$D"/olive.py waxbill woodcock darter && bash "$D"/compile.sh waxbill waxbill_min woodcock woodcock_min darter darter_min; } || exit 1
{ python3 "$D"/check.py waxbill && python3 "$D"/check.py woodcock && python3 "$D"/check.py darter && python3 "$D"/lexcmp.py waxbill woodcock darter; } || exit 1
base='kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min dunlin_min:r falcon_min waxbill_min woodcock_min darter_min manakin_min lorikeet_min jacamar_min whimbrel_min swan_min goldcrest_min ibisbill_min spoonbill_min hawfinch_min waxwing_min tinamou_min auklet_min pitta_min potoo_min bushtit_min fulvetta_min pintail_min roller_min seriema_min grosbeak_min fantail_min courser_min sunbird_min kinglet_min palmchat_min gallinule_min sapsucker_min woodlark_min reedling_min goldeneye_min'
python3 "$D"/olive.py
bash "$D"/compile.sh olive
study='kagu_min spoonbill_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min dunlin_min:r falcon_min waxbill_min woodcock_min darter_min'
SEED=2649541 PANEL=1,2,3,5,7,10,11,13,14,16,17,18,19,21,22,25 python3 "$D"/bench.py oliveCheck @"$B"/broad 2 .82 $study olive:24576 olive:16384 olive:16385 olive:16386 olive:16576 olive:16833 olive:17414
python3 "$D"/olive_results.py oliveCheck
arms="$study olive:8192 olive:0 olive:1 olive:2 olive:3 olive:5 olive:9 olive:17 olive:33 olive:64 olive:65 olive:128 olive:192 olive:193 olive:257 olive:449 olive:513 olive:1024 olive:1030"
SEED=7153631 python3 "$D"/bench.py oliveI @"$B"/indigo 1 1.89 $arms
SEED=8752119 python3 "$D"/bench.py oliveA @"$B"/alpine 0 1.89 $arms
python3 "$D"/olive_results.py oliveI oliveA|tee "$D"/olive50.txt
SEED=5715471 python3 "$D"/bench.py oliveV @"$B"/vale 1 1.89 $arms
SEED=9497133 python3 "$D"/bench.py oliveD @"$B"/dune 1 1.89 $arms
python3 "$D"/olive_results.py oliveI oliveA oliveV oliveD|tee "$D"/olive100.txt
