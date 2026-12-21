set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
{ python3 "$D"/shama.py shama tattler crake && bash "$D"/compile.sh shama shama_min tattler tattler_min crake crake_min; } || exit 1
{ python3 "$D"/check.py shama && python3 "$D"/check.py tattler && python3 "$D"/check.py crake && python3 "$D"/lexcmp.py shama tattler crake; } || exit 1
base='kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min dunlin_min:r falcon_min spoonbill_min shama_min tattler_min crake_min fulvetta_min pintail_min roller_min seriema_min grosbeak_min fantail_min courser_min sunbird_min kinglet_min palmchat_min gallinule_min sapsucker_min woodlark_min reedling_min goldeneye_min'
study='shama_min tattler_min crake_min kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min dunlin_min:r falcon_min spoonbill_min grove:0 grove:1 grove:2 grove:5 grove:9 grove:10 grove:17 grove:18 grove:33 grove:41 grove:65 grove:73 grove:129 grove:130 grove:137 grove:257 grove:265'
SEED=8108765 python3 "$D"/bench.py groveF @"$B"/fjord 1 1.89 $study
SEED=5334101 python3 "$D"/bench.py groveT @"$B"/tundra 0 1.89 $study
python3 "$D"/grove_results.py groveF groveT|tee "$D"/grove50.txt
SEED=4431296 python3 "$D"/bench.py groveM @"$B"/mesa 1 1.89 $study
SEED=2138995 python3 "$D"/bench.py groveA @"$B"/aspen 2 1.89 $study
python3 "$D"/grove_results.py groveF groveT groveM groveA|tee "$D"/grove100.txt
