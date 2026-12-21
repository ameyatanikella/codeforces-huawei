set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
{ python3 "$D"/tidepool.py sunbeam thrasher catbird && bash "$D"/compile.sh sunbeam sunbeam_min thrasher thrasher_min catbird catbird_min; } || exit 1
{ python3 "$D"/check.py sunbeam && python3 "$D"/check.py thrasher && python3 "$D"/check.py catbird && python3 "$D"/lexcmp.py sunbeam thrasher catbird; } || exit 1
base='kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min dunlin_min:r falcon_min spoonbill_min seriema_min sunbeam_min thrasher_min catbird_min'
python3 "$D"/tidepool_cases.py
study='sunbeam_min thrasher_min catbird_min kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min dunlin_min:r falcon_min spoonbill_min seriema_min courser_min sunbird_min kinglet_min palmchat_min gallinule_min sapsucker_min nene_min kea_min puffbird_min shriketit_min gerygone_min topknot_min'
names=$(echo "kagu_min $study"|tr ' ' '\n'|awk 'NF && !/:r/ && !seen[$0]++'|paste -s -d, -)
probes='cadence:0 cadence:1 cadence:2 cadence:5 cadence:6 cadence:9 cadence:10 cadence:17 cadence:18 cadence:33 cadence:34 cadence:129 cadence:130'
SEED=6513807 python3 "$D"/bench.py tidepoolR @"$B"/rainpool 0 1.89 $study $probes
SEED=7326370 python3 "$D"/bench.py tidepoolF @"$B"/fishpond 0 1.89 $study $probes
python3 "$D"/release_pairs.py "$names" tidepoolR tidepoolF|tee "$D"/tidepool50.txt
python3 "$D"/cadence_results.py tidepoolR tidepoolF|tee "$D"/tidepoolProbe50.txt
SEED=8138933 python3 "$D"/bench.py tidepoolS @"$B"/snowline 0 1.89 $study $probes
SEED=8951496 python3 "$D"/bench.py tidepoolM @"$B"/murmur 0 1.89 $study $probes
python3 "$D"/release_pairs.py "$names" tidepoolR tidepoolF tidepoolS tidepoolM|tee "$D"/tidepool100.txt
python3 "$D"/cadence_results.py tidepoolR tidepoolF tidepoolS tidepoolM|tee "$D"/tidepoolProbe100.txt
