set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
{ python3 "$D"/basalt.py coquette bluebird shrikelet && bash "$D"/compile.sh coquette coquette_min bluebird bluebird_min shrikelet shrikelet_min; } || exit 1
{ python3 "$D"/check.py coquette && python3 "$D"/check.py bluebird && python3 "$D"/check.py shrikelet && python3 "$D"/lexcmp.py coquette bluebird shrikelet; } || exit 1
base='kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min dunlin_min:r falcon_min coquette_min bluebird_min shrikelet_min whimbrel_min swan_min goldcrest_min ibisbill_min spoonbill_min hawfinch_min waxwing_min tinamou_min auklet_min pitta_min potoo_min bushtit_min fulvetta_min pintail_min roller_min seriema_min grosbeak_min fantail_min courser_min sunbird_min kinglet_min palmchat_min gallinule_min sapsucker_min woodlark_min reedling_min goldeneye_min'
study='kagu_min spoonbill_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min dunlin_min:r falcon_min coquette_min bluebird_min shrikelet_min basalt:0 basalt:1 basalt:2 basalt:3 basalt:6 basalt:7 basalt:9 basalt:11 basalt:15 basalt:19 basalt:35 basalt:43 basalt:129 basalt:131 basalt:256 basalt:259 basalt:299 basalt:513 basalt:523'
SEED=2713317 python3 "$D"/bench.py basaltH @"$B"/heath 3 1.89 $study
SEED=5176117 python3 "$D"/bench.py basaltM @"$B"/mesa 1 1.89 $study
python3 "$D"/basalt_results.py basaltH basaltM|tee "$D"/basalt50.txt
SEED=8557431 python3 "$D"/bench.py basaltW @"$B"/willow 1 1.89 $study
SEED=8193643 python3 "$D"/bench.py basaltA @"$B"/aspen 0 1.89 $study
python3 "$D"/basalt_results.py basaltH basaltM basaltW basaltA|tee "$D"/basalt100.txt
