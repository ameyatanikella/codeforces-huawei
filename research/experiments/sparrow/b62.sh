set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
{ python3 "$D"/switchback.py && bash "$D"/compile.sh switchback; } || exit 1; { python3 "$D"/dovekie.py dovekie grackle warbler && bash "$D"/compile.sh dovekie dovekie_min grackle grackle_min warbler warbler_min; } || exit 1
{ python3 "$D"/check.py dovekie && python3 "$D"/check.py grackle && python3 "$D"/check.py warbler && python3 "$D"/lexcmp.py dovekie grackle warbler; } || exit 1
base='kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min dunlin_min:r falcon_min dovekie_min grackle_min warbler_min gull_min barbet_min munia_min manakin_min lorikeet_min jacamar_min whimbrel_min swan_min goldcrest_min ibisbill_min spoonbill_min hawfinch_min waxwing_min tinamou_min auklet_min pitta_min potoo_min bushtit_min fulvetta_min pintail_min roller_min seriema_min grosbeak_min fantail_min courser_min sunbird_min kinglet_min palmchat_min gallinule_min sapsucker_min woodlark_min reedling_min goldeneye_min'
study='dovekie_min grackle_min warbler_min kagu_min spoonbill_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min dunlin_min:r falcon_min switchback:0 switchback:1 switchback:2 switchback:3 switchback:4 switchback:5 switchback:6 switchback:7 switchback:8 switchback:9 switchback:10 switchback:11 switchback:12 switchback:13 switchback:14 switchback:15'
SEED=7493241 python3 "$D"/bench.py swingS @"$B"/spruce 1 1.89 $study
python3 "$D"/switchback_results.py swingS
SEED=7719821 python3 "$D"/bench.py swingB @"$B"/birch 1 1.89 $study
python3 "$D"/switchback_results.py swingS swingB|tee "$D"/swing50.txt
SEED=7474407 python3 "$D"/bench.py swingC @"$B"/canyon 0 1.89 $study
SEED=7982114 python3 "$D"/bench.py swingT @"$B"/tundra 2 1.89 $study
python3 "$D"/switchback_results.py swingS swingB swingC swingT|tee "$D"/swing100.txt
python3 "$D"/retained.py swingS swingB swingC swingT|tee "$D"/retained100.txt
