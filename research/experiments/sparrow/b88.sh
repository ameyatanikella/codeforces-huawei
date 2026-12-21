set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
{ python3 "$D"/glissade_mini.py && python3 "$D"/jaybrush.py cotinga sunangel greenlet && bash "$D"/compile.sh cotinga cotinga_min sunangel sunangel_min greenlet greenlet_min glissade_base; } || exit 1
{ python3 "$D"/check.py cotinga && python3 "$D"/check.py sunangel && python3 "$D"/check.py greenlet && python3 "$D"/lexcmp.py cotinga sunangel greenlet; } || exit 1
base='kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min dunlin_min:r falcon_min spoonbill_min seriema_min cotinga_min sunangel_min greenlet_min'
python3 "$D"/jaybrush_cases.py
study='glissade_base cotinga_min sunangel_min greenlet_min kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min dunlin_min:r falcon_min spoonbill_min seriema_min courser_min sunbird_min kinglet_min palmchat_min gallinule_min sapsucker_min nene_min kea_min puffbird_min woodlark_min reedling_min goldeneye_min'
names=$(echo "kagu_min $study"|tr ' ' '\n'|awk 'NF && !/:r/ && !seen[$0]++'|paste -s -d, -)
probes='glissade:0 glissade:1 glissade:3 glissade:5 glissade:9 glissade:17 glissade:33 glissade:65 glissade:129 glissade:513 glissade:1025 glissade:2049'
SEED=6056901 python3 "$D"/bench.py jaybrushR @"$B"/runoff 0 1.89 $study $probes
SEED=6869464 python3 "$D"/bench.py jaybrushS @"$B"/sandpit 0 1.89 $study $probes
python3 "$D"/release_pairs.py "$names" jaybrushR jaybrushS|tee "$D"/jaybrush50.txt
python3 "$D"/glissade_results.py jaybrushR jaybrushS|tee "$D"/jaybrushProbe50.txt
SEED=7682027 python3 "$D"/bench.py jaybrushF @"$B"/forest 0 1.89 $study $probes
SEED=8494590 python3 "$D"/bench.py jaybrushC @"$B"/copse 0 1.89 $study $probes
python3 "$D"/release_pairs.py "$names" jaybrushR jaybrushS jaybrushF jaybrushC|tee "$D"/jaybrush100.txt
python3 "$D"/glissade_results.py jaybrushR jaybrushS jaybrushF jaybrushC|tee "$D"/jaybrushProbe100.txt
