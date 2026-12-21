set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
python3 "$D"/highwater.py
bash "$D"/compile.sh highwater
base='kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min spoonbill_min'
SEED=3956678 PANEL=1,2,3,5,6,7,9,10,11,14,17,18,20,22,23,24,25 python3 "$D"/bench.py waterCheck @"$B"/broad 0 .87 $base highwater:8192 highwater:8193 highwater:8194 highwater:8195 highwater:8197 highwater:8201 highwater:8209 highwater:8257 highwater:9217 highwater:10240 highwater:14336 highwater:14337
python3 "$D"/highwater_results.py waterCheck
