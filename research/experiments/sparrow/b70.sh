set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
{ python3 "$D"/shelduck.py shelduck bufflehead phalarope && bash "$D"/compile.sh shelduck shelduck_min bufflehead bufflehead_min phalarope phalarope_min; } || exit 1
{ python3 "$D"/check.py shelduck && python3 "$D"/check.py bufflehead && python3 "$D"/check.py phalarope && python3 "$D"/lexcmp.py shelduck bufflehead phalarope; } || exit 1
base='kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min dunlin_min:r falcon_min shelduck_min bufflehead_min phalarope_min ibisbill_min spoonbill_min hawfinch_min waxwing_min tinamou_min auklet_min pitta_min potoo_min bushtit_min fulvetta_min pintail_min roller_min seriema_min grosbeak_min fantail_min courser_min sunbird_min kinglet_min palmchat_min gallinule_min sapsucker_min woodlark_min reedling_min goldeneye_min'
study='shelduck_min bufflehead_min phalarope_min kagu_min spoonbill_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min dunlin_min:r falcon_min equinox:0 equinox:1 equinox:2 equinox:4 equinox:8 equinox:16 equinox:32 equinox:64 equinox:128 equinox:256 equinox:512 equinox:1024 equinox:2048 equinox:4096 equinox:8192 equinox:16384 equinox:32768 equinox:65536 equinox:4608 equinox:4112 equinox:4128 equinox:8704 equinox:5120 equinox:12288 equinox:12800'
SEED=2948122 python3 "$D"/bench.py equinoxC @"$B"/canyon 2 1.89 $study
SEED=4823711 python3 "$D"/bench.py equinoxH @"$B"/heath 1 1.89 $study
python3 "$D"/equinox_results.py equinoxC equinoxH | tee "$D"/equinox50.txt
SEED=3915873 python3 "$D"/bench.py equinoxA @"$B"/aspen 2 1.89 $study
SEED=6987211 python3 "$D"/bench.py equinoxW @"$B"/willow 2 1.89 $study
python3 "$D"/equinox_results.py equinoxC equinoxH equinoxA equinoxW | tee "$D"/equinox100.txt
