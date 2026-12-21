set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
{ python3 "$D"/fieldfare.py fieldfare catbird forktail && bash "$D"/compile.sh fieldfare fieldfare_min catbird catbird_min forktail forktail_min; } || exit 1
{ python3 "$D"/check.py fieldfare && python3 "$D"/check.py catbird && python3 "$D"/check.py forktail && python3 "$D"/lexcmp.py fieldfare catbird forktail; } || exit 1
base='kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min dunlin_min:r falcon_min spoonbill_min fieldfare_min catbird_min forktail_min pitta_min potoo_min bushtit_min fulvetta_min pintail_min roller_min seriema_min grosbeak_min fantail_min courser_min sunbird_min kinglet_min palmchat_min gallinule_min sapsucker_min woodlark_min reedling_min goldeneye_min'
study='fieldfare_min catbird_min forktail_min kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min dunlin_min:r falcon_min spoonbill_min marina:0 marina:1 marina:2 marina:5 marina:6 marina:9 marina:10 marina:17 marina:18 marina:33 marina:65 marina:66 marina:81 marina:82 marina:129 marina:257 marina:513 marina:1025 marina:1026'
SEED=5971164 python3 "$D"/bench.py marinaC @"$B"/canyon 0 1.88 $study
SEED=1744971 python3 "$D"/bench.py marinaT @"$B"/tundra 1 1.88 $study
python3 "$D"/marina_results.py marinaC marinaT|tee "$D"/marina50.txt
SEED=5971298 python3 "$D"/bench.py marinaW @"$B"/willow 2 1.88 $study
SEED=5778920 python3 "$D"/bench.py marinaA @"$B"/aspen 0 1.88 $study
python3 "$D"/marina_results.py marinaC marinaT marinaW marinaA|tee "$D"/marina100.txt
