set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
{ python3 "$D"/rove.py swamphen fieldwren pipile && bash "$D"/compile.sh swamphen swamphen_min fieldwren fieldwren_min pipile pipile_min; } || exit 1
{ python3 "$D"/check.py swamphen && python3 "$D"/check.py fieldwren && python3 "$D"/check.py pipile && python3 "$D"/lexcmp.py swamphen fieldwren pipile; } || exit 1
base='kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min dunlin_min:r falcon_min spoonbill_min seriema_min swamphen_min fieldwren_min pipile_min palmchat_min gallinule_min sapsucker_min woodlark_min reedling_min goldeneye_min'
python3 "$D"/rove_cases.py
study='swamphen_min fieldwren_min pipile_min kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min dunlin_min:r falcon_min spoonbill_min seriema_min courser_min sunbird_min kinglet_min palmchat_min gallinule_min sapsucker_min '
names=$(echo "kagu_min $study"|tr ' ' '\n'|awk 'NF && !/:r/ && !seen[$0]++'|paste -s -d, -)
probes='tidal:0 tidal:1 tidal:2 tidal:3 tidal:11 tidal:35 tidal:129 tidal:130 tidal:131 tidal:163 tidal:515'
SEED=4413707 python3 "$D"/bench.py roveG @"$B"/gully 0 1.89 $study $probes
SEED=5226270 python3 "$D"/bench.py roveL @"$B"/lowland 0 1.89 $study $probes
python3 "$D"/release_pairs.py "$names" roveG roveL|tee "$D"/rove50.txt
python3 "$D"/tidal_results.py roveG roveL|tee "$D"/roveProbe50.txt
SEED=6038833 python3 "$D"/bench.py roveT @"$B"/thicket 0 1.89 $study $probes
SEED=6851396 python3 "$D"/bench.py roveP @"$B"/pampas 0 1.89 $study $probes
python3 "$D"/release_pairs.py "$names" roveG roveL roveT roveP|tee "$D"/rove100.txt
python3 "$D"/tidal_results.py roveG roveL roveT roveP|tee "$D"/roveProbe100.txt
