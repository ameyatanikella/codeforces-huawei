set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
{ python3 "$D"/brook.py woodlark reedling goldeneye && bash "$D"/compile.sh woodlark woodlark_min reedling reedling_min goldeneye goldeneye_min; } || exit 1
{ python3 "$D"/check.py woodlark && python3 "$D"/check.py reedling && python3 "$D"/check.py goldeneye && python3 "$D"/lexcmp.py woodlark reedling goldeneye; } || exit 1
base='kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min dunlin_min:r falcon_min spoonbill_min woodlark_min reedling_min goldeneye_min seriema_min grosbeak_min fantail_min courser_min sunbird_min kinglet_min palmchat_min gallinule_min sapsucker_min'
study='woodlark_min reedling_min goldeneye_min kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min dunlin_min:r falcon_min spoonbill_min courser_min sunbird_min kinglet_min fulvetta_min pintail_min roller_min seriema_min grosbeak_min fantail_min'
names="$(echo "$study"|tr ' ' '\n'|grep -v :|paste -sd ',' -)"
bash "$D"/skylift_probe.sh > "$B"/skylift_probe.log 2>&1 || { tail -12 "$B"/skylift_probe.log; echo "check skylift"; }
bash "$D"/cadence_probe.sh > "$B"/cadence_probe.log 2>&1 || { tail -12 "$B"/cadence_probe.log; echo "check cadence"; }
bash "$D"/skylift_match.sh > "$B"/skylift_match.log 2>&1 || { tail -10 "$B"/skylift_match.log; echo "check paired controls"; }
python3 "$D"/equal_next.py
others="$(cat "$B"/equal_next_arms.txt)"
SEED=7109947 python3 "$D"/bench.py equalNextL @"$B"/lagoon 2 1.89 $study $others
SEED=7092814 python3 "$D"/bench.py equalNextM @"$B"/mesa 2 1.89 $study $others
python3 "$D"/equal_next_results.py equalNextL equalNextM|tee "$D"/equalNext90.txt
python3 "$D"/release_pairs.py "$names" equalNextL equalNextM|tee "$D"/brook50.txt
SEED=7111963 python3 "$D"/bench.py brookA @"$B"/alpine 0 1.89 $study
SEED=4741301 python3 "$D"/bench.py brookH @"$B"/heath 0 1.89 $study
python3 "$D"/release_pairs.py "$names" equalNextL equalNextM brookA brookH|tee "$D"/brook100.txt
