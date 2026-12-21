set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
{ python3 "$D"/sawgrass.py shriketit gerygone topknot && bash "$D"/compile.sh shriketit shriketit_min gerygone gerygone_min topknot topknot_min; } || exit 1
{ python3 "$D"/check.py shriketit && python3 "$D"/check.py gerygone && python3 "$D"/check.py topknot && python3 "$D"/lexcmp.py shriketit gerygone topknot; } || exit 1
base='kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min dunlin_min:r falcon_min spoonbill_min seriema_min shriketit_min gerygone_min topknot_min woodlark_min reedling_min goldeneye_min'
python3 "$D"/sawgrass_cases.py
study='shriketit_min gerygone_min topknot_min kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min dunlin_min:r falcon_min spoonbill_min seriema_min courser_min sunbird_min kinglet_min palmchat_min gallinule_min sapsucker_min nene_min kea_min puffbird_min woodlark_min reedling_min goldeneye_min'
names=$(echo "kagu_min $study"|tr ' ' '\n'|awk 'NF && !/:r/ && !seen[$0]++'|paste -s -d, -)
probes=''
SEED=5794413 python3 "$D"/bench.py sawgrassA @"$B"/atoll 0 1.89 $study
SEED=6606976 python3 "$D"/bench.py sawgrassR @"$B"/rill 0 1.89 $study
python3 "$D"/release_pairs.py "$names" sawgrassA sawgrassR|tee "$D"/sawgrass50.txt
SEED=7419539 python3 "$D"/bench.py sawgrassS @"$B"/shrub 0 1.89 $study
SEED=8232102 python3 "$D"/bench.py sawgrassT @"$B"/terrace 0 1.89 $study
python3 "$D"/release_pairs.py "$names" sawgrassA sawgrassR sawgrassS sawgrassT|tee "$D"/sawgrass100.txt
