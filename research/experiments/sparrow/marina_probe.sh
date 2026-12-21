set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
python3 "$D"/marina.py
bash "$D"/compile.sh marina
base="kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min spoonbill_min"
SEED=7750321 PANEL=1,2,3,5,6,7,9,10,11,14,17,18,20,22,23,24,25 python3 "$D"/bench.py marinaCheck @"$B"/broad 2 .73 $base marina:32768 marina:32769 marina:32770 marina:32833 marina:32849 marina:32897 marina:33025 marina:33281 marina:33793
python3 "$D"/marina_results.py marinaCheck
