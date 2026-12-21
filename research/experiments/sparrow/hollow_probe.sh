set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
if [ ! -e "$D"/midBand.csv ];then bash "$D"/band_medium.sh > "$B"/band_medium2.log 2>&1 || { tail -6 "$B"/band_medium2.log;echo "check medium retry"; };fi
python3 "$D"/hollow.py
bash "$D"/compile.sh hollow
base='kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min spoonbill_min'
SEED=2387961 PANEL=1,2,3,5,6,7,9,10,11,14,17,18,20,22,23,24,25 python3 "$D"/bench.py hollowCheck @"$B"/broad 0 .78 $base hollow:32768 hollow:32769 hollow:32770 hollow:32771 hollow:32772 hollow:32777 hollow:32801 hollow:32900
python3 "$D"/hollow_results.py hollowCheck
