set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
{ python3 "$D"/honeyguide.py honeyguide rosefinch thrasher && bash "$D"/compile.sh honeyguide honeyguide_min rosefinch rosefinch_min thrasher thrasher_min; } || exit 1
{ python3 "$D"/check.py honeyguide && python3 "$D"/check.py rosefinch && python3 "$D"/check.py thrasher && python3 "$D"/lexcmp.py honeyguide rosefinch thrasher; } || exit 1
base='kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min dunlin_min:r falcon_min spoonbill_min honeyguide_min rosefinch_min thrasher_min pitta_min potoo_min bushtit_min fulvetta_min pintail_min roller_min seriema_min grosbeak_min fantail_min courser_min sunbird_min kinglet_min palmchat_min gallinule_min sapsucker_min woodlark_min reedling_min goldeneye_min'
study='honeyguide_min rosefinch_min thrasher_min kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min dunlin_min:r falcon_min spoonbill_min pendulum:0 pendulum:1 pendulum:2 pendulum:4 pendulum:9 pendulum:10 pendulum:12 pendulum:17 pendulum:18 pendulum:20 pendulum:33 pendulum:34 pendulum:36 pendulum:65 pendulum:66 pendulum:68 pendulum:129 pendulum:130 pendulum:257 pendulum:258 pendulum:513 pendulum:514 pendulum:516 pendulum:1028 pendulum:4097 pendulum:4098'
SEED=5797795 python3 "$D"/bench.py pendulumA @"$B"/alpine 1 1.89 $study
SEED=2981757 python3 "$D"/bench.py pendulumC @"$B"/canyon 2 1.89 $study
python3 "$D"/pendulum_results.py pendulumA pendulumC|tee "$D"/pendulum50.txt
SEED=6112381 python3 "$D"/bench.py pendulumM @"$B"/mesa 0 1.89 $study
SEED=1983173 python3 "$D"/bench.py pendulumV @"$B"/vale 1 1.89 $study
python3 "$D"/pendulum_results.py pendulumA pendulumC pendulumM pendulumV|tee "$D"/pendulum100.txt
