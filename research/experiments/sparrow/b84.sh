set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
{ python3 "$D"/spillbank.py aracari guan motacilla && bash "$D"/compile.sh aracari aracari_min guan guan_min motacilla motacilla_min; } || exit 1
{ python3 "$D"/check.py aracari && python3 "$D"/check.py guan && python3 "$D"/check.py motacilla && python3 "$D"/lexcmp.py aracari guan motacilla; } || exit 1
base='kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min dunlin_min:r falcon_min spoonbill_min seriema_min aracari_min guan_min motacilla_min palmchat_min gallinule_min sapsucker_min woodlark_min reedling_min goldeneye_min'
python3 "$D"/spillbank_cases.py
study='aracari_min guan_min motacilla_min kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min dunlin_min:r falcon_min spoonbill_min seriema_min courser_min sunbird_min kinglet_min palmchat_min gallinule_min sapsucker_min '
names=$(echo "kagu_min $study"|tr ' ' '\n'|awk 'NF && !/:r/ && !seen[$0]++'|paste -s -d, -)
probes='highwater:0 highwater:1 highwater:5 highwater:9 highwater:65 highwater:1025 highwater:2048 highwater:6144 highwater:6145 highwater:6149 highwater:7169'
SEED=5098531 python3 "$D"/bench.py spillbankD @"$B"/dell 0 1.89 $study $probes
SEED=5911094 python3 "$D"/bench.py spillbankH @"$B"/hedgerow 0 1.89 $study $probes
python3 "$D"/release_pairs.py "$names" spillbankD spillbankH|tee "$D"/spillbank50.txt
python3 "$D"/highwater_results.py spillbankD spillbankH|tee "$D"/spillbankProbe50.txt
SEED=6723657 python3 "$D"/bench.py spillbankC @"$B"/cavern 0 1.89 $study $probes
SEED=7536220 python3 "$D"/bench.py spillbankT @"$B"/tarn 0 1.89 $study $probes
python3 "$D"/release_pairs.py "$names" spillbankD spillbankH spillbankC spillbankT|tee "$D"/spillbank100.txt
python3 "$D"/highwater_results.py spillbankD spillbankH spillbankC spillbankT|tee "$D"/spillbankProbe100.txt
