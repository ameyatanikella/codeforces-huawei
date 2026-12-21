set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
python3 "$D"/basalt.py
bash "$D"/compile.sh basalt
base="kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min"
SEED=7248233 PANEL=1,2,4,6,7,9,11,12,13,16,17,18,20,21,22,24,25 python3 "$D"/bench.py basaltCheck @"$B"/broad 2 .75 $base basalt:16384 basalt:16385 basalt:16386 basalt:16387 basalt:16391 basalt:16683 basalt:16907
python3 "$D"/basalt_results.py basaltCheck
