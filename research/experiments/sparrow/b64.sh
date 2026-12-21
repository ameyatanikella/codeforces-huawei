set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
{ python3 "$D"/maturity.py && bash "$D"/compile.sh maturity; } || exit 1; { python3 "$D"/sorrel.py bustard woodpecker kingbird && bash "$D"/compile.sh bustard bustard_min woodpecker woodpecker_min kingbird kingbird_min; } || exit 1
{ python3 "$D"/check.py bustard && python3 "$D"/check.py woodpecker && python3 "$D"/check.py kingbird && python3 "$D"/lexcmp.py bustard woodpecker kingbird; } || exit 1
base='kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min dunlin_min:r falcon_min bunting_min redwing_min brant_min gull_min barbet_min munia_min manakin_min lorikeet_min jacamar_min bustard_min woodpecker_min kingbird_min whimbrel_min swan_min goldcrest_min ibisbill_min spoonbill_min hawfinch_min waxwing_min tinamou_min auklet_min pitta_min potoo_min bushtit_min fulvetta_min pintail_min roller_min seriema_min grosbeak_min fantail_min courser_min sunbird_min kinglet_min palmchat_min gallinule_min sapsucker_min woodlark_min reedling_min goldeneye_min'
arms='kagu_min spoonbill_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min dunlin_min:r falcon_min bunting_min redwing_min brant_min maturity:8192 maturity:0 maturity:1 maturity:2 maturity:4 maturity:8 maturity:16 maturity:32 maturity:64 maturity:65 maturity:66 maturity:68 maturity:72 maturity:80 maturity:96 maturity:128 maturity:192 maturity:512 maturity:576 maturity:2048 maturity:2112 maturity:4096 maturity:4160 maturity:6656 maturity:6720 bustard_min woodpecker_min kingbird_min'
SEED=7736053 python3 "$D"/bench.py matF @"$B"/fjord 0 1.89 $arms
SEED=7182087 python3 "$D"/bench.py matA @"$B"/aspen 1 1.89 $arms
python3 "$D"/maturity_results.py matF matA |tee "$D"/maturity50.txt
SEED=7526111 python3 "$D"/bench.py matH @"$B"/heath 0 1.89 $arms
SEED=7887612 python3 "$D"/bench.py matP @"$B"/prairie 2 1.89 $arms
python3 "$D"/maturity_results.py matF matA matH matP|tee "$D"/maturity100.txt
study='kagu_min spoonbill_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min dunlin_min:r falcon_min bustard_min woodpecker_min kingbird_min sorrel:0 sorrel:1 sorrel:2 sorrel:3 sorrel:4 sorrel:7 sorrel:9 sorrel:17 sorrel:32 sorrel:39 sorrel:47 sorrel:64 sorrel:65 sorrel:67 sorrel:128 sorrel:129 sorrel:131 sorrel:135 sorrel:167'
SEED=8341977 python3 "$D"/bench.py sorrelB @"$B"/birch 0 1.87 $study
SEED=8384725 python3 "$D"/bench.py sorrelS @"$B"/spruce 1 1.87 $study
python3 "$D"/sorrel_results.py sorrelB sorrelS|tee "$D"/sorrel50.txt
