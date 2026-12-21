set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
{ python3 "$D"/conifer.py && bash "$D"/compile.sh conifer; } || exit 1; { python3 "$D"/conifer.py nene kea puffbird && bash "$D"/compile.sh nene nene_min kea kea_min puffbird puffbird_min; } || exit 1
{ python3 "$D"/check.py nene && python3 "$D"/check.py kea && python3 "$D"/check.py puffbird && python3 "$D"/lexcmp.py nene kea puffbird; } || exit 1
base='kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min dunlin_min:r falcon_min spoonbill_min nene_min kea_min puffbird_min courser_min sunbird_min kinglet_min palmchat_min gallinule_min sapsucker_min woodlark_min reedling_min goldeneye_min'
python3 "$D"/conifer_cases.py
study='nene_min kea_min puffbird_min kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min dunlin_min:r falcon_min spoonbill_min courser_min sunbird_min kinglet_min woodlark_min reedling_min goldeneye_min'
tests="$(for i in {0..32};do echo conifer:$i;done)"
SEED=6619634 python3 "$D"/bench.py coniferA @"$B"/ascent 0 1.87 $study $tests
SEED=9237076 python3 "$D"/bench.py coniferR @"$B"/arroyo 0 1.87 $study $tests
python3 "$D"/conifer_results.py coniferA coniferR |tee "$D"/conifer50.txt
SEED=6800973 python3 "$D"/bench.py coniferC @"$B"/crater 0 1.87 $study $tests
SEED=4220915 python3 "$D"/bench.py coniferG @"$B"/clearing 0 1.87 $study $tests
python3 "$D"/conifer_results.py coniferA coniferR coniferC coniferG |tee "$D"/conifer100.txt
