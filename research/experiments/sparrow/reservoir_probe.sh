set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
python3 "$D"/reservoir.py
bash "$D"/compile.sh reservoir
base="kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min"
SEED=1358993 PANEL=1,2,3,5,6,7,9,10,11,14,17,18,20,22,23,24,25 python3 "$D"/bench.py reservoirCheck @"$B"/fjord 1 .72 $base reservoir:32768 reservoir:32769 reservoir:32770 reservoir:32772 reservoir:32800 reservoir:32842 reservoir:32916 reservoir:33792
python3 "$D"/reservoir_results.py reservoirCheck
