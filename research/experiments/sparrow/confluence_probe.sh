set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
python3 "$D"/confluence_math.py
python3 "$D"/confluence.py
bash "$D"/compile.sh confluence
base="kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min spoonbill_min"
SEED=7823962 PANEL=1,2,3,5,6,7,9,10,11,14,17,18,20,22,23,24,25 python3 "$D"/bench.py confluenceCheck @"$B"/broad 2 .72 $base confluence:32768 confluence:32769 confluence:32770 confluence:32771 confluence:32773 confluence:32778 confluence:32907 confluence:32779 confluence:32777
python3 "$D"/confluence_results.py confluenceCheck
