set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
{ python3 "$D"/swallow.py swallow merganser rosella && bash "$D"/compile.sh swallow swallow_min merganser merganser_min rosella rosella_min; } || exit 1
{ python3 "$D"/check.py swallow && python3 "$D"/check.py merganser && python3 "$D"/check.py rosella && python3 "$D"/lexcmp.py swallow merganser rosella; } || exit 1
base='kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min dunlin_min:r falcon_min swallow_min merganser_min rosella_min manakin_min lorikeet_min jacamar_min whimbrel_min swan_min goldcrest_min ibisbill_min spoonbill_min hawfinch_min waxwing_min tinamou_min auklet_min pitta_min potoo_min bushtit_min fulvetta_min pintail_min roller_min seriema_min grosbeak_min fantail_min courser_min sunbird_min kinglet_min palmchat_min gallinule_min sapsucker_min woodlark_min reedling_min goldeneye_min'
study="kagu_min spoonbill_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min dunlin_min:r falcon_min swallow_min merganser_min rosella_min brass:8192 brass:0 brass:1 brass:3 brass:5 brass:8 brass:9 brass:11 brass:13 brass:17 brass:33 brass:25 brass:41"
SEED=3571417 python3 "$D"/bench.py brassC @"$B"/canyon 0 1.89 $study
SEED=3971417 python3 "$D"/bench.py brassM @"$B"/mesa 0 1.89 $study
python3 "$D"/brass_results.py brassC brassM|tee "$D"/brass50.txt
SEED=3036117 python3 "$D"/bench.py brassT @"$B"/tundra 1 1.89 $study
SEED=3571373 python3 "$D"/bench.py brassA @"$B"/alpine 2 1.89 $study
python3 "$D"/brass_results.py brassC brassM brassT brassA|tee "$D"/brass100.txt
