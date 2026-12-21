set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
{ python3 "$D"/saffron.py cockatoo galah budgie && bash "$D"/compile.sh cockatoo cockatoo_min galah galah_min budgie budgie_min; } || exit 1
{ python3 "$D"/check.py cockatoo && python3 "$D"/check.py galah && python3 "$D"/check.py budgie && python3 "$D"/lexcmp.py cockatoo galah budgie; } || exit 1
base='kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min dunlin_min:r falcon_min spoonbill_min seriema_min cockatoo_min galah_min budgie_min woodlark_min reedling_min goldeneye_min'
python3 "$D"/saffron_cases.py
study='cockatoo_min galah_min budgie_min kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min dunlin_min:r falcon_min spoonbill_min seriema_min courser_min sunbird_min kinglet_min palmchat_min gallinule_min sapsucker_min nene_min kea_min puffbird_min shriketit_min gerygone_min topknot_min'
names=$(echo "kagu_min $study"|tr ' ' '\n'|awk 'NF && !/:r/ && !seen[$0]++'|paste -s -d, -)
probes='meridian:99 meridian:0 meridian:1 meridian:2 meridian:3 meridian:4 meridian:5 meridian:6 meridian:7 meridian:8'
SEED=8496370 python3 "$D"/bench.py saffronK @"$B"/knoll 0 1.89 $study $probes
SEED=9308933 python3 "$D"/bench.py saffronO @"$B"/outwash 0 1.89 $study $probes
python3 "$D"/release_pairs.py "$names" saffronK saffronO|tee "$D"/saffron50.txt
python3 "$D"/meridian_results.py saffronK saffronO|tee "$D"/saffronProbe50.txt
SEED=10121496 python3 "$D"/bench.py saffronR @"$B"/ridgeway 0 1.89 $study $probes
SEED=10934059 python3 "$D"/bench.py saffronB @"$B"/bracken 0 1.89 $study $probes
python3 "$D"/release_pairs.py "$names" saffronK saffronO saffronR saffronB|tee "$D"/saffron100.txt
python3 "$D"/meridian_results.py saffronK saffronO saffronR saffronB|tee "$D"/saffronProbe100.txt
