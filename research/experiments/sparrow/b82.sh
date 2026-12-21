set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
{ python3 "$D"/meridian.py && bash "$D"/compile.sh meridian; } || exit 1; { python3 "$D"/meridian.py palmchat gallinule sapsucker && bash "$D"/compile.sh palmchat palmchat_min gallinule gallinule_min sapsucker sapsucker_min; } || exit 1
{ python3 "$D"/check.py palmchat && python3 "$D"/check.py gallinule && python3 "$D"/check.py sapsucker && python3 "$D"/lexcmp.py palmchat gallinule sapsucker; } || exit 1
base='kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min dunlin_min:r falcon_min spoonbill_min seriema_min palmchat_min gallinule_min sapsucker_min courser_min sunbird_min kinglet_min'
python3 "$D"/meridian_cases.py
bash "$D"/viaduct_probe.sh > "$B"/viaduct_probe.log 2>&1 || { tail -12 "$B"/viaduct_probe.log; echo "check viaduct"; }
study='palmchat_min gallinule_min sapsucker_min kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min dunlin_min:r falcon_min spoonbill_min seriema_min courser_min sunbird_min kinglet_min fantail_min grosbeak_min fulvetta_min pintail_min roller_min'
probes='meridian:99 meridian:0 meridian:1 meridian:2 meridian:3 meridian:4 meridian:5 meridian:6 meridian:7 meridian:8'
SEED=5952103 python3 "$D"/bench.py meridianI @"$B"/inlet 0 1.89 $study $probes
SEED=3410789 python3 "$D"/bench.py meridianF @"$B"/foothill 0 1.89 $study $probes
python3 "$D"/meridian_results.py meridianI meridianF|tee "$D"/meridian50.txt
SEED=7629368 python3 "$D"/bench.py meridianS @"$B"/islet 0 1.89 $study $probes
SEED=4931775 python3 "$D"/bench.py meridianM @"$B"/meadow 0 1.89 $study $probes
python3 "$D"/meridian_results.py meridianI meridianF meridianS meridianM|tee "$D"/meridian100.txt
