set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
{ python3 "$D"/summit.py courser sunbird kinglet && bash "$D"/compile.sh courser courser_min sunbird sunbird_min kinglet kinglet_min; } || exit 1
{ python3 "$D"/check.py courser && python3 "$D"/check.py sunbird && python3 "$D"/check.py kinglet && python3 "$D"/lexcmp.py courser sunbird kinglet; } || exit 1
base='kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min dunlin_min:r falcon_min spoonbill_min courser_min sunbird_min kinglet_min fulvetta_min pintail_min roller_min seriema_min grosbeak_min fantail_min'
study='courser_min sunbird_min kinglet_min kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min dunlin_min:r falcon_min spoonbill_min seriema_min grosbeak_min fantail_min fulvetta_min pintail_min roller_min pitta_min potoo_min bushtit_min'
names='kagu_min,dunlin_min,spinnaker,v38_original,v36d,falcon_min,spoonbill_min,seriema_min,grosbeak_min,fantail_min,fulvetta_min,pintail_min,roller_min,pitta_min,potoo_min,bushtit_min,courser_min,sunbird_min,kinglet_min'
bash "$D"/summit_medium.sh > "$B"/summit_medium.log 2>&1 || { tail -12 "$B"/summit_medium.log; exit 1; }
SEED=3867743 python3 "$D"/bench.py summitT @"$B"/tundra 2 1.89 $study
SEED=5187605 python3 "$D"/bench.py summitD @"$B"/dune 0 1.89 $study
python3 "$D"/release_pairs.py "$names" summitT summitD|tee "$D"/summit50.txt
bash "$D"/tidal_probe.sh > "$B"/tidal_probe.log 2>&1 || { tail -16 "$B"/tidal_probe.log; echo "check tidal"; }
bash "$D"/highwater_probe.sh > "$B"/highwater_probe.log 2>&1 || { tail -16 "$B"/highwater_probe.log; echo "check highwater"; }
bash "$D"/spillway_probe.sh > "$B"/spillway_probe.log 2>&1 || { tail -16 "$B"/spillway_probe.log; echo "check spillway"; }
SEED=2671153 python3 "$D"/bench.py summitH @"$B"/heath 1 1.89 $study
SEED=6772313 python3 "$D"/bench.py summitL @"$B"/lagoon 1 1.89 $study
python3 "$D"/release_pairs.py "$names" summitT summitD summitH summitL|tee "$D"/summit100.txt
