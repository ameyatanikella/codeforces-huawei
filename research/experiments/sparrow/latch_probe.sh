set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
python3 "$D"/latch.py
bash "$D"/compile.sh latch
base="kagu_min kagu_min:r spinnaker spinnaker:r v36d v38_original v38_original:r dunlin_min"
SEED=5720764 PANEL=1,2,3,5,6,7,9,10,11,14,17,18,20,22,23,24,25 python3 "$D"/bench.py latchCheck @"$B"/broad 1 .68 $base latch:0 latch:32769 latch:32770 latch:32832 latch:32896 latch:34944 latch:36864 latch:40960 latch:49152
python3 "$D"/latch_results.py latchCheck
