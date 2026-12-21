set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
python3 "$D"/grove.py
bash "$D"/compile.sh grove
base='kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min spoonbill_min'
SEED=2413767 PANEL=1,2,3,5,6,7,9,10,11,14,17,18,20,22,23,24,25 python3 "$D"/bench.py groveCheck @"$B"/broad 2 .76 $base grove:32768 grove:32769 grove:32770 grove:32777 grove:32785 grove:32801 grove:32897 grove:32773
python3 "$D"/grove_results.py groveCheck
