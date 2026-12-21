set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
{ python3 "$D"/serin.py serin pewee shrikebill && bash "$D"/compile.sh serin serin_min pewee pewee_min shrikebill shrikebill_min; } || exit 1
{ python3 "$D"/check.py serin && python3 "$D"/check.py pewee && python3 "$D"/check.py shrikebill && python3 "$D"/lexcmp.py serin pewee shrikebill; } || exit 1
base='kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min dunlin_min:r falcon_min spoonbill_min serin_min pewee_min shrikebill_min pitta_min potoo_min bushtit_min fulvetta_min pintail_min roller_min seriema_min grosbeak_min fantail_min courser_min sunbird_min kinglet_min palmchat_min gallinule_min sapsucker_min woodlark_min reedling_min goldeneye_min'
study='serin_min pewee_min shrikebill_min kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min dunlin_min:r falcon_min spoonbill_min hollow:0 hollow:1 hollow:2 hollow:3 hollow:4 hollow:9 hollow:10 hollow:11 hollow:17 hollow:18 hollow:19 hollow:33 hollow:34 hollow:35 hollow:65 hollow:66 hollow:67 hollow:131 hollow:257 hollow:513 hollow:1025 hollow:1027'
SEED=7738921 python3 "$D"/bench.py hollowS @"$B"/spruce 1 1.89 $study
SEED=9512736 python3 "$D"/bench.py hollowP @"$B"/prairie 2 1.89 $study
python3 "$D"/hollow_results.py hollowS hollowP|tee "$D"/hollow50.txt
SEED=3657981 python3 "$D"/bench.py hollowH @"$B"/heath 0 1.89 $study
SEED=3122564 python3 "$D"/bench.py hollowW @"$B"/willow 2 1.89 $study
python3 "$D"/hollow_results.py hollowS hollowP hollowH hollowW|tee "$D"/hollow100.txt
